#include "sylar/address.h"

int main() {
    auto ipv4 = sylar::Address::LookupAnyIPAddress("127.0.0.1:8020", AF_UNSPEC);
    auto ipv6 = sylar::Address::LookupAnyIPAddress("[::1]:8090", AF_UNSPEC);
    if(!ipv4 || ipv4->getFamily() != AF_INET || ipv4->getPort() != 8020
            || !ipv6 || ipv6->getFamily() != AF_INET6 || ipv6->getPort() != 8090) {
        std::cerr << "Failed to resolve HTTP listen addresses\n";
        return 1;
    }
    return 0;
}
