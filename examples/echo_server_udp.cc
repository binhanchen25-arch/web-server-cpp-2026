#include "hilar/socket.h"
#include "hilar/log.h"
#include "hilar/iomanager.h"

static hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void run() {
    hilar::IPAddress::ptr addr = hilar::Address::LookupAnyIPAddress("0.0.0.0:8050");
    hilar::Socket::ptr sock = hilar::Socket::CreateUDP(addr);
    if(sock->bind(addr)) {
        HILAR_LOG_INFO(g_logger) << "udp bind : " << *addr;
    } else {
        HILAR_LOG_ERROR(g_logger) << "udp bind : " << *addr << " fail";
        return;
    }
    while(true) {
        char buff[1024];
        hilar::Address::ptr from(new hilar::IPv4Address);
        int len = sock->recvFrom(buff, 1024, from);
        if(len > 0) {
            buff[len] = '\0';
            HILAR_LOG_INFO(g_logger) << "recv: " << buff << " from: " << *from;
            len = sock->sendTo(buff, len, from);
            if(len < 0) {
                HILAR_LOG_INFO(g_logger) << "send: " << buff << " to: " << *from
                    << " error=" << len;
            }
        }
    }
}

int main(int argc, char** argv) {
    hilar::IOManager iom(1);
    iom.schedule(run);
    return 0;
}
