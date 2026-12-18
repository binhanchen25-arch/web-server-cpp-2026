#include "sylar/http/http_server.h"
#include "sylar/log.h"
#include <csignal>

int main() {
    signal(SIGPIPE, SIG_IGN);
    SYLAR_LOG_ROOT()->setLevel(sylar::LogLevel::INFO);
    sylar::IOManager io(1);
    bool started = false;
    io.schedule([&]() {
        auto addr = sylar::Address::LookupAnyIPAddress("0.0.0.0:8020");
        auto server = std::make_shared<sylar::http::HttpServer>(true);
        if(!addr || !server->bind(addr)) {
            SYLAR_LOG_ERROR(SYLAR_LOG_ROOT()) << "Cannot listen on 0.0.0.0:8020";
            return;
        }

        server->getServletDispatch()->addServlet("/hello", [](
                sylar::http::HttpRequest::ptr, sylar::http::HttpResponse::ptr response,
                sylar::http::HttpSession::ptr) {
            response->setHeader("Content-Type", "text/plain; charset=utf-8");
            response->setBody("Hello, Sylar!\n");
            return 0;
        });
        started = server->start();
    });
    io.stop();
    return started ? 0 : 1;
}
