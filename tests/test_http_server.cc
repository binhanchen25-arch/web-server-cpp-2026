#include "sylar/sylar.h"

using namespace sylar::http;

namespace {

// Exercise the accepted connection without opening a listening port.
class AcceptedSocket : public sylar::Socket {
public:
    explicit AcceptedSocket(int fd) : Socket(AF_UNIX, SOCK_STREAM) {
        sylar::FdMgr::GetInstance()->get(fd, true);
        m_sock = fd;
        m_isConnected = true;
    }

    int send(const void* data, size_t size, int) override {
        return ::write(m_sock, data, size);
    }
};

class TestServer : public HttpServer {
public:
    using HttpServer::HttpServer;
    using HttpServer::handleClient;
};

bool exchange(int fd, const std::string& request, const std::string& status,
              const std::string& body) {
    if(write(fd, request.data(), request.size()) != (ssize_t)request.size()) {
        return false;
    }
    std::string response;
    char buffer[1024];
    while(response.find(body) == std::string::npos) {
        auto n = recv(fd, buffer, sizeof(buffer), 0);
        if(n <= 0) {
            break;
        }
        response.append(buffer, n);
    }
    if(response.find("HTTP/1.1 " + status) != 0 || response.find(body) == std::string::npos) {
        std::cerr << "Unexpected response for " << request << response << std::endl;
        return false;
    }
    return true;
}

}

int main() {
    int pair[2];
    if(socketpair(AF_UNIX, SOCK_STREAM, 0, pair) != 0) {
        return 1;
    }

    sylar::IOManager io(1, false, "http_test");
    io.schedule([&]() {
        TestServer server(true);
        server.getServletDispatch()->addServlet("/form", [](HttpRequest::ptr request,
                HttpResponse::ptr response, HttpSession::ptr) {
            response->setBody(request->getParam("q") + ":" + request->getParam("name")
                              + ":" + request->getCookie("id"));
            return 0;
        });
        server.getServletDispatch()->addGlobServlet("/files/*", [](HttpRequest::ptr request,
                HttpResponse::ptr response, HttpSession::ptr) {
            response->setBody(request->getPath());
            return 0;
        });
        server.handleClient(std::make_shared<AcceptedSocket>(pair[0]));
    });

    const std::string headers = " HTTP/1.1\r\nHost: localhost\r\nConnection: keep-alive\r\n";
    bool ok = exchange(pair[1], "POST /form?q=one%20two" + headers
                       + "Cookie: id=42\r\nContent-Type: application/x-www-form-urlencoded\r\n"
                         "Content-Length: 10\r\n\r\nname=Sylar", "200 OK", "\r\n\r\none two:Sylar:42")
        && exchange(pair[1], "GET /files/test" + headers + "\r\n", "200 OK", "\r\n\r\n/files/test")
        && exchange(pair[1], "GET /_/status" + headers + "\r\n", "404 Not Found", "</html>")
        && exchange(pair[1], "GET /_/config HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n",
                    "404 Not Found", "</html>");
    close(pair[1]);
    io.stop();
    return ok ? 0 : 1;
}
