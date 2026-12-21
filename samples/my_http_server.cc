#include "hilar/http/http_server.h"
#include "hilar/log.h"

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();
hilar::IOManager::ptr worker;
void run() {
    g_logger->setLevel(hilar::LogLevel::INFO);
    hilar::Address::ptr addr = hilar::Address::LookupAnyIPAddress("0.0.0.0:8020");
    if(!addr) {
        HILAR_LOG_ERROR(g_logger) << "get address error";
        return;
    }

    hilar::http::HttpServer::ptr http_server(new hilar::http::HttpServer(true, worker.get()));
    //hilar::http::HttpServer::ptr http_server(new hilar::http::HttpServer(true));
    bool ssl = false;
    while(!http_server->bind(addr, ssl)) {
        HILAR_LOG_ERROR(g_logger) << "bind " << *addr << " fail";
        sleep(1);
    }

    if(ssl) {
        //http_server->loadCertificates("/home/apps/soft/hilar/keys/server.crt", "/home/apps/soft/hilar/keys/server.key");
    }

    http_server->start();
}

int main(int argc, char** argv) {
    hilar::IOManager iom(1);
    worker.reset(new hilar::IOManager(4, false));
    iom.schedule(run);
    return 0;
}
