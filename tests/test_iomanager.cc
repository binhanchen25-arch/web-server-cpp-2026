#include "hilar/hilar.h"
#include "hilar/iomanager.h"
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <sys/epoll.h>

hilar::Logger::ptr g_logger = HILAR_LOG_ROOT();

int sock = 0;

void test_fiber() {
    HILAR_LOG_INFO(g_logger) << "test_fiber sock=" << sock;

    //sleep(3);

    //close(sock);
    //hilar::IOManager::GetThis()->cancelAll(sock);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    fcntl(sock, F_SETFL, O_NONBLOCK);

    sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    inet_pton(AF_INET, "115.239.210.27", &addr.sin_addr.s_addr);

    if(!connect(sock, (const sockaddr*)&addr, sizeof(addr))) {
    } else if(errno == EINPROGRESS) {
        HILAR_LOG_INFO(g_logger) << "add event errno=" << errno << " " << strerror(errno);
        hilar::IOManager::GetThis()->addEvent(sock, hilar::IOManager::READ, [](){
            HILAR_LOG_INFO(g_logger) << "read callback";
        });
        hilar::IOManager::GetThis()->addEvent(sock, hilar::IOManager::WRITE, [](){
            HILAR_LOG_INFO(g_logger) << "write callback";
            //close(sock);
            hilar::IOManager::GetThis()->cancelEvent(sock, hilar::IOManager::READ);
            close(sock);
        });
    } else {
        HILAR_LOG_INFO(g_logger) << "else " << errno << " " << strerror(errno);
    }

}

void test1() {
    std::cout << "EPOLLIN=" << EPOLLIN
              << " EPOLLOUT=" << EPOLLOUT << std::endl;
    hilar::IOManager iom(2, false);
    iom.schedule(&test_fiber);
}

hilar::Timer::ptr s_timer;
void test_timer() {
    hilar::IOManager iom(2);
    s_timer = iom.addTimer(1000, [](){
        static int i = 0;
        HILAR_LOG_INFO(g_logger) << "hello timer i=" << i;
        if(++i == 3) {
            s_timer->reset(2000, true);
            //s_timer->cancel();
        }
    }, true);
}

int main(int argc, char** argv) {
    //test1();
    test_timer();
    return 0;
}
