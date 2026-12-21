#include "hilar/http/http.h"
#include "hilar/log.h"

void test_request() {
    hilar::http::HttpRequest::ptr req(new hilar::http::HttpRequest);
    req->setHeader("host" , "www.sylar.top");
    req->setBody("hello hilar");
    req->dump(std::cout) << std::endl;
}

void test_response() {
    hilar::http::HttpResponse::ptr rsp(new hilar::http::HttpResponse);
    rsp->setHeader("X-X", "hilar");
    rsp->setBody("hello hilar");
    rsp->setStatus((hilar::http::HttpStatus)400);
    rsp->setClose(false);

    rsp->dump(std::cout) << std::endl;
}

int main(int argc, char** argv) {
    test_request();
    test_response();
    return 0;
}
