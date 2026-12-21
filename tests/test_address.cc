#include "hilar/address.h"
#include "hilar/log.h"

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void test() {
    std::vector<hilar::Address::ptr> addrs;

    HILAR_LOG_INFO(g_logger) << "begin";
    bool v = hilar::Address::Lookup(addrs, "localhost:3080");
    //bool v = hilar::Address::Lookup(addrs, "www.baidu.com", AF_INET);
    //bool v = hilar::Address::Lookup(addrs, "www.sylar.top", AF_INET);
    HILAR_LOG_INFO(g_logger) << "end";
    if(!v) {
        HILAR_LOG_ERROR(g_logger) << "lookup fail";
        return;
    }

    for(size_t i = 0; i < addrs.size(); ++i) {
        HILAR_LOG_INFO(g_logger) << i << " - " << addrs[i]->toString();
    }

    auto addr = hilar::Address::LookupAny("localhost:4080");
    if(addr) {
        HILAR_LOG_INFO(g_logger) << *addr;
    } else {
        HILAR_LOG_ERROR(g_logger) << "error";
    }
}

void test_iface() {
    std::multimap<std::string, std::pair<hilar::Address::ptr, uint32_t> > results;

    bool v = hilar::Address::GetInterfaceAddresses(results);
    if(!v) {
        HILAR_LOG_ERROR(g_logger) << "GetInterfaceAddresses fail";
        return;
    }

    for(auto& i: results) {
        HILAR_LOG_INFO(g_logger) << i.first << " - " << i.second.first->toString() << " - "
            << i.second.second;
    }
}

void test_ipv4() {
    //auto addr = hilar::IPAddress::Create("www.sylar.top");
    auto addr = hilar::IPAddress::Create("127.0.0.8");
    if(addr) {
        HILAR_LOG_INFO(g_logger) << addr->toString();
    }
}

int main(int argc, char** argv) {
    //test_ipv4();
    //test_iface();
    test();
    return 0;
}
