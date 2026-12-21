#include "http_server.h"
#include "hilar/log.h"
#include "hilar/http/servlets/config_servlet.h"
#include "hilar/http/servlets/status_servlet.h"

namespace hilar {
namespace http {

static hilar::Logger::ptr g_logger = HILAR_LOG_NAME("system");

HttpServer::HttpServer(bool keepalive
               ,hilar::IOManager* worker
               ,hilar::IOManager* io_worker
               ,hilar::IOManager* accept_worker)
    :TcpServer(worker, io_worker, accept_worker)
    ,m_isKeepalive(keepalive) {
    m_dispatch.reset(new ServletDispatch);

    m_type = "http";
    m_dispatch->addServlet("/_/status", Servlet::ptr(new StatusServlet));
    m_dispatch->addServlet("/_/config", Servlet::ptr(new ConfigServlet));
}

void HttpServer::setName(const std::string& v) {
    TcpServer::setName(v);
    m_dispatch->setDefault(std::make_shared<NotFoundServlet>(v));
}

void HttpServer::handleClient(Socket::ptr client) {
    HILAR_LOG_DEBUG(g_logger) << "handleClient " << *client;
    HttpSession::ptr session(new HttpSession(client));
    do {
        auto req = session->recvRequest();
        if(!req) {
            HILAR_LOG_DEBUG(g_logger) << "recv http request fail, errno="
                << errno << " errstr=" << strerror(errno)
                << " cliet:" << *client << " keep_alive=" << m_isKeepalive;
            break;
        }

        HttpResponse::ptr rsp(new HttpResponse(req->getVersion()
                            ,req->isClose() || !m_isKeepalive));
        rsp->setHeader("Server", getName());
        m_dispatch->handle(req, rsp, session);
        if(session->sendResponse(rsp) <= 0) {
            break;
        }

        if(!m_isKeepalive || req->isClose() || rsp->isClose()) {
            break;
        }
    } while(true);
    session->close();
}

}
}
