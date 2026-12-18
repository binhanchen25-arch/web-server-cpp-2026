#include "application.h"

#include <csignal>
#include "sylar/config.h"
#include "sylar/env.h"
#include "sylar/http/http_server.h"
#include "sylar/worker.h"

namespace sylar {

static Logger::ptr g_logger = SYLAR_LOG_NAME("system");
static auto g_servers_conf =
    Config::Lookup("servers", std::vector<TcpServerConf>(), "HTTP server configuration");

bool Application::init(int argc, char** argv) {
    auto env = EnvMgr::GetInstance();
    env->addHelp("s", "start the HTTP server");
    env->addHelp("c", "configuration directory (default: ./conf beside the executable)");
    env->addHelp("p", "print help");
    if(!env->init(argc, argv) || env->has("p") || !env->has("s")) {
        env->printHelp();
        return false;
    }

    Config::LoadFromConfDir(env->getConfigPath());
    return true;
}

int Application::run() {
    signal(SIGPIPE, SIG_IGN);
    IOManager main_io(1, true, "main");
    bool started = false;
    main_io.schedule([&]() {
        started = startServers();
        if(started) {
            // All listeners may be running on named workers.
            main_io.addTimer(60000, []() {}, true);
        }
    });
    main_io.stop();
    WorkerMgr::GetInstance()->stop();
    return started ? 0 : 1;
}

static IOManager* getWorker(const std::string& name) {
    if(name.empty()) {
        return IOManager::GetThis();
    }
    auto worker = WorkerMgr::GetInstance()->getAsIOManager(name);
    if(!worker) {
        SYLAR_LOG_ERROR(g_logger) << "Unknown HTTP worker " << name;
    }
    return worker.get();
}

bool Application::startServers() {
    const auto configs = g_servers_conf->getValue();
    if(configs.empty()) {
        SYLAR_LOG_ERROR(g_logger) << "No HTTP servers configured";
        return false;
    }
    for(const auto& conf : configs) {
        if(!conf.isValid()) {
            SYLAR_LOG_ERROR(g_logger) << "Invalid HTTP server configuration for type=" << conf.type;
            return false;
        }
    }

    WorkerMgr::GetInstance()->init();
    std::vector<http::HttpServer::ptr> servers;
    for(const auto& conf : configs) {
        auto accept = getWorker(conf.accept_worker);
        auto io = getWorker(conf.io_worker);
        auto process = getWorker(conf.process_worker);
        if(!accept || !io || !process) {
            return false;
        }

        std::vector<Address::ptr> addresses;
        for(const auto& endpoint : conf.address) {
            auto addr = Address::LookupAnyIPAddress(endpoint, AF_UNSPEC);
            if(!addr || !addr->getPort()) {
                SYLAR_LOG_ERROR(g_logger) << "Invalid HTTP address " << endpoint;
                return false;
            }
            addresses.push_back(addr);
        }

        auto server = std::make_shared<http::HttpServer>(conf.keepalive, process, io, accept);
        if(!conf.name.empty()) {
            server->setName(conf.name);
        }
        server->setRecvTimeout(conf.timeout);
        server->setConf(conf);

        std::vector<Address::ptr> failures;
        if(!server->bind(addresses, failures, conf.ssl)) {
            return false;
        }
        if(conf.ssl && !server->loadCertificates(conf.cert_file, conf.key_file)) {
            return false;
        }
        servers.push_back(server);
    }

    for(auto& server : servers) {
        server->start();
    }
    return true;
}

}
