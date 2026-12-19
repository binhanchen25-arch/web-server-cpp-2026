#include "sylar/streams/load_balance.h"
#include <iostream>

int main() {
    // Exercise registration and subscription locally without connecting to ZooKeeper.
    auto discovery = std::make_shared<sylar::ZKServiceDiscovery>("127.0.0.1:2181");
    discovery->registerServer("example.org", "blog", "127.0.0.1:8090", "http");
    std::unordered_map<std::string, std::unordered_map<std::string,
        std::unordered_map<std::string, std::string>>> registrations;
    discovery->listRegisterServer(registrations);
    if(registrations["example.org"]["blog"]["127.0.0.1:8090"] != "http") {
        std::cerr << "Missing HTTP service registration\n";
        return 1;
    }

    sylar::SDLoadBalance balance(discovery);
    balance.initConf({{"example.org", {{"blog", "round_robin"}}}});
    std::unordered_map<std::string, std::unordered_set<std::string>> queries;
    discovery->listQueryServer(queries);
    if(!queries["example.org"].count("blog")) {
        std::cerr << "Missing service subscription\n";
        return 1;
    }

    auto pool = balance.get("example.org", "blog", true);
    if(!std::dynamic_pointer_cast<sylar::RoundRobinLoadBalance>(pool)
            || pool->get() || balance.get("example.org", "blog") != pool) {
        std::cerr << "Expected an empty round-robin pool for blog\n";
        return 1;
    }
    return 0;
}
