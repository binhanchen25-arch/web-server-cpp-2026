#include "hilar/http/http_server.h"
#include "hilar/log.h"

static hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

#define XX(...) #__VA_ARGS__


hilar::IOManager::ptr worker;
void run() {
    g_logger->setLevel(hilar::LogLevel::INFO);
    //hilar::http::HttpServer::ptr server(new hilar::http::HttpServer(true, worker.get(), hilar::IOManager::GetThis()));
    hilar::http::HttpServer::ptr server(new hilar::http::HttpServer(true));
    hilar::Address::ptr addr = hilar::Address::LookupAnyIPAddress("0.0.0.0:8020");
    while(!server->bind(addr)) {
        sleep(2);
    }
    auto sd = server->getServletDispatch();
    sd->addServlet("/hilar/xx", [](hilar::http::HttpRequest::ptr req
                ,hilar::http::HttpResponse::ptr rsp
                ,hilar::http::HttpSession::ptr session) {
            rsp->setBody(req->toString());
            return 0;
    });

    sd->addGlobServlet("/hilar/*", [](hilar::http::HttpRequest::ptr req
                ,hilar::http::HttpResponse::ptr rsp
                ,hilar::http::HttpSession::ptr session) {
            rsp->setBody("Glob:\r\n" + req->toString());
            return 0;
    });

    sd->addGlobServlet("/hilarx/*", [](hilar::http::HttpRequest::ptr req
                ,hilar::http::HttpResponse::ptr rsp
                ,hilar::http::HttpSession::ptr session) {
            rsp->setBody(XX(<html>
<head><title>404 Not Found</title></head>
<body>
<center><h1>404 Not Found</h1></center>
<hr><center>nginx/1.16.0</center>
</body>
</html>
<!-- a padding to disable MSIE and Chrome friendly error page -->
<!-- a padding to disable MSIE and Chrome friendly error page -->
<!-- a padding to disable MSIE and Chrome friendly error page -->
<!-- a padding to disable MSIE and Chrome friendly error page -->
<!-- a padding to disable MSIE and Chrome friendly error page -->
<!-- a padding to disable MSIE and Chrome friendly error page -->
));
            return 0;
    });

    server->start();
}

int main(int argc, char** argv) {
    hilar::IOManager iom(1, true, "main");
    worker.reset(new hilar::IOManager(3, false, "worker"));
    iom.schedule(run);
    return 0;
}
