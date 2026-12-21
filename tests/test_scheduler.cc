#include "hilar/hilar.h"

static hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

void test_fiber() {
    static int s_count = 5;
    HILAR_LOG_INFO(g_logger) << "test in fiber s_count=" << s_count;

    sleep(1);
    if(--s_count >= 0) {
        hilar::Scheduler::GetThis()->schedule(&test_fiber, hilar::GetThreadId());
    }
}

int main(int argc, char** argv) {
    HILAR_LOG_INFO(g_logger) << "main";
    hilar::Scheduler sc(3, false, "test");
    sc.start();
    sleep(2);
    HILAR_LOG_INFO(g_logger) << "schedule";
    sc.schedule(&test_fiber);
    sc.stop();
    HILAR_LOG_INFO(g_logger) << "over";
    return 0;
}
