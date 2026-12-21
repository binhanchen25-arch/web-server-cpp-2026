#include "hilar/hilar.h"

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void run_in_fiber() {
    HILAR_LOG_INFO(g_logger) << "run_in_fiber begin";
    hilar::Fiber::YieldToHold();
    HILAR_LOG_INFO(g_logger) << "run_in_fiber end";
    hilar::Fiber::YieldToHold();
}

void test_fiber() {
    HILAR_LOG_INFO(g_logger) << "main begin -1";
    {
        hilar::Fiber::GetThis();
        HILAR_LOG_INFO(g_logger) << "main begin";
        hilar::Fiber::ptr fiber(new hilar::Fiber(run_in_fiber));
        fiber->swapIn();
        HILAR_LOG_INFO(g_logger) << "main after swapIn";
        fiber->swapIn();
        HILAR_LOG_INFO(g_logger) << "main after end";
        fiber->swapIn();
    }
    HILAR_LOG_INFO(g_logger) << "main after end2";
}

int main(int argc, char** argv) {
    hilar::Thread::SetName("main");

    std::vector<hilar::Thread::ptr> thrs;
    for(int i = 0; i < 3; ++i) {
        thrs.push_back(hilar::Thread::ptr(
                    new hilar::Thread(&test_fiber, "name_" + std::to_string(i))));
    }
    for(auto i : thrs) {
        i->join();
    }
    return 0;
}
