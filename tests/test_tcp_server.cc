#include "hilar/tcp_server.h"
#include "hilar/iomanager.h"
#include "hilar/log.h"

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void run() {
    auto addr = hilar::Address::LookupAny("0.0.0.0:8033");
    //auto addr2 = hilar::UnixAddress::ptr(new hilar::UnixAddress("/tmp/unix_addr"));
    std::vector<hilar::Address::ptr> addrs;
    addrs.push_back(addr);
    //addrs.push_back(addr2);

    hilar::TcpServer::ptr tcp_server(new hilar::TcpServer);
    std::vector<hilar::Address::ptr> fails;
    while(!tcp_server->bind(addrs, fails)) {
        sleep(2);
    }
    tcp_server->start();
    
}
int main(int argc, char** argv) {
    hilar::IOManager iom(2);
    iom.schedule(run);
    return 0;
}
