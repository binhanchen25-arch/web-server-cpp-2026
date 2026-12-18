#include "sylar/http/http.h"

using namespace sylar::http;

int main() {
    HttpRequest request(0x10);
    request.setHeader("Connection", "Keep-Alive");
    request.init();
    if(request.isClose() || request.toString() != "GET / HTTP/1.0\r\nconnection: keep-alive\r\n\r\n") {
        std::cerr << "Unexpected HTTP request\n";
        return 1;
    }

    auto response = request.createResponse();
    response->setHeader("Connection", "close");
    response->setHeader("Content-Type", "text/plain");
    response->setCookie("id", "42");
    response->setBody("hello");
    if(response->toString() != "HTTP/1.0 200 OK\r\nContent-Type: text/plain\r\n"
            "Set-Cookie: id=42\r\nconnection: keep-alive\r\ncontent-length: 5\r\n\r\nhello") {
        std::cerr << "Unexpected HTTP response\n" << *response;
        return 1;
    }
    return 0;
}
