#include <iostream>
#include "hilar/log.h"
#include "hilar/util.h"

int main(int argc, char** argv) {
    hilar::Logger::ptr logger(new hilar::Logger);
    logger->addAppender(hilar::LogAppender::ptr(new hilar::StdoutLogAppender));

    hilar::FileLogAppender::ptr file_appender(new hilar::FileLogAppender("./log.txt"));
    hilar::LogFormatter::ptr fmt(new hilar::LogFormatter("%d%T%p%T%m%n"));
    file_appender->setFormatter(fmt);
    file_appender->setLevel(hilar::LogLevel::ERROR);

    logger->addAppender(file_appender);

    //hilar::LogEvent::ptr event(new hilar::LogEvent(__FILE__, __LINE__, 0, hilar::GetThreadId(), hilar::GetFiberId(), time(0)));
    //event->getSS() << "hello hilar log";
    //logger->log(hilar::LogLevel::DEBUG, event);
    std::cout << "hello hilar log" << std::endl;

    HILAR_LOG_INFO(logger) << "test macro";
    HILAR_LOG_ERROR(logger) << "test macro error";

    HILAR_LOG_FMT_ERROR(logger, "test macro fmt error %s", "aa");

    auto l = hilar::LoggerMgr::GetInstance()->getLogger("xx");
    HILAR_LOG_INFO(l) << "xxx";
    return 0;
}
