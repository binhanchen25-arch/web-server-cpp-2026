#include "hilar/hilar.h"
#include <unistd.h>

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

int count = 0;
//hilar::RWMutex s_mutex;
hilar::Mutex s_mutex;

void fun1() {
    HILAR_LOG_INFO(g_logger) << "name: " << hilar::Thread::GetName()
                             << " this.name: " << hilar::Thread::GetThis()->getName()
                             << " id: " << hilar::GetThreadId()
                             << " this.id: " << hilar::Thread::GetThis()->getId();

    for(int i = 0; i < 100000; ++i) {
        //hilar::RWMutex::WriteLock lock(s_mutex);
        hilar::Mutex::Lock lock(s_mutex);
        ++count;
    }
}

void fun2() {
    while(true) {
        HILAR_LOG_INFO(g_logger) << "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx";
    }
}

void fun3() {
    while(true) {
        HILAR_LOG_INFO(g_logger) << "========================================";
    }
}

int main(int argc, char** argv) {
    HILAR_LOG_INFO(g_logger) << "thread test begin";
    YAML::Node root = YAML::LoadFile("/home/hilar/test/hilar/bin/conf/log2.yml");
    hilar::Config::LoadFromYaml(root);

    std::vector<hilar::Thread::ptr> thrs;
    for(int i = 0; i < 1; ++i) {
        hilar::Thread::ptr thr(new hilar::Thread(&fun2, "name_" + std::to_string(i * 2)));
        //hilar::Thread::ptr thr2(new hilar::Thread(&fun3, "name_" + std::to_string(i * 2 + 1)));
        thrs.push_back(thr);
        //thrs.push_back(thr2);
    }

    for(size_t i = 0; i < thrs.size(); ++i) {
        thrs[i]->join();
    }
    HILAR_LOG_INFO(g_logger) << "thread test end";
    HILAR_LOG_INFO(g_logger) << "count=" << count;

    return 0;
}
