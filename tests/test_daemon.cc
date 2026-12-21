#include "hilar/daemon.h"
#include "hilar/iomanager.h"
#include "hilar/log.h"

static hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

hilar::Timer::ptr timer;
int server_main(int argc, char** argv) {
    HILAR_LOG_INFO(g_logger) << hilar::ProcessInfoMgr::GetInstance()->toString();
    hilar::IOManager iom(1);
    timer = iom.addTimer(1000, [](){
            HILAR_LOG_INFO(g_logger) << "onTimer";
            static int count = 0;
            if(++count > 10) {
                exit(1);
            }
    }, true);
    return 0;
}

int main(int argc, char** argv) {
    return hilar::start_daemon(argc, argv, server_main, argc != 1);
}
