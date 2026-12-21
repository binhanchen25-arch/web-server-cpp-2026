#include "hilar/env.h"
#include <unistd.h>
#include <iostream>
#include <fstream>

struct A {
    A() {
        std::ifstream ifs("/proc/" + std::to_string(getpid()) + "/cmdline", std::ios::binary);
        std::string content;
        content.resize(4096);

        ifs.read(&content[0], content.size());
        content.resize(ifs.gcount());

        for(size_t i = 0; i < content.size(); ++i) {
            std::cout << i << " - " << content[i] << " - " << (int)content[i] << std::endl;
        }
    }
};

A a;

int main(int argc, char** argv) {
    std::cout << "argc=" << argc << std::endl;
    hilar::EnvMgr::GetInstance()->addHelp("s", "start with the terminal");
    hilar::EnvMgr::GetInstance()->addHelp("d", "run as daemon");
    hilar::EnvMgr::GetInstance()->addHelp("p", "print help");
    if(!hilar::EnvMgr::GetInstance()->init(argc, argv)) {
        hilar::EnvMgr::GetInstance()->printHelp();
        return 0;
    }

    std::cout << "exe=" << hilar::EnvMgr::GetInstance()->getExe() << std::endl;
    std::cout << "cwd=" << hilar::EnvMgr::GetInstance()->getCwd() << std::endl;

    std::cout << "path=" << hilar::EnvMgr::GetInstance()->getEnv("PATH", "xxx") << std::endl;
    std::cout << "test=" << hilar::EnvMgr::GetInstance()->getEnv("TEST", "") << std::endl;
    std::cout << "set env " << hilar::EnvMgr::GetInstance()->setEnv("TEST", "yy") << std::endl;
    std::cout << "test=" << hilar::EnvMgr::GetInstance()->getEnv("TEST", "") << std::endl;
    if(hilar::EnvMgr::GetInstance()->has("p")) {
        hilar::EnvMgr::GetInstance()->printHelp();
    }
    return 0;
}
