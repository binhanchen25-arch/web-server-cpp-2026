#include "sylar/http/http_parser.h"

using namespace sylar::http;

int main() {
    if(StringToHttpMethod("PATCH") != HttpMethod::PATCH
            || std::string(HttpMethodToString(HttpMethod::PATCH)) != "PATCH") {
        return 1;
    }
    std::string request = "POST /submit?x=42 HTTP/1.1\r\nHost: localhost\r\n"
                          "Content-Type: application/json\r\nContent-Length: 7\r\n\r\n"
                          "{\"a\":1}";
    HttpRequestParser parser;
    const size_t used = parser.execute(&request[0], request.size());
    auto data = parser.getData();
    if(parser.hasError() || !parser.isFinished() || parser.getContentLength() != 7
            || request.substr(0, request.size() - used) != "{\"a\":1}"
            || data->getMethod() != HttpMethod::POST || data->getPath() != "/submit"
            || data->getParam("x") != "42" || data->getHeader("host") != "localhost") {
        std::cerr << "HTTP request parsing failed\n";
        return 1;
    }

    for(std::string input : {"@/path {}", "<message />", "PROPFIND / HTTP/1.1\r\n\r\n",
                             "GETTING / HTTP/1.1\r\n\r\n"}) {
        input.push_back('\0');
        HttpRequestParser invalid;
        invalid.execute(&input[0], input.size());
        if(!invalid.hasError()) {
            std::cerr << "Unexpected request accepted: " << input << std::endl;
            return 1;
        }
    }
    return 0;
}
