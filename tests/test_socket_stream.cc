#include "sylar/fd_manager.h"
#include "sylar/streams/socket_stream.h"
#include <iostream>

namespace {

// socketpair bypasses the socket/accept hooks that normally register descriptors.
class PairSocket : public sylar::Socket {
public:
    explicit PairSocket(int fd) : Socket(AF_UNIX, SOCK_STREAM) {
        sylar::FdMgr::GetInstance()->get(fd, true);
        m_sock = fd;
        m_isConnected = true;
    }
};

}

int main() {
    int pair[2];
    if(socketpair(AF_UNIX, SOCK_STREAM, 0, pair) != 0) {
        return 1;
    }

    // Different block sizes exercise both scatter and gather across block boundaries.
    const std::string payload("hello\0world", 11);
    const int size = static_cast<int>(payload.size());
    bool sent = false;
    bool received = false;
    sylar::IOManager io(1);
    io.schedule([&]() {
        sylar::SocketStream reader(std::make_shared<PairSocket>(pair[0]));
        auto buffer = std::make_shared<sylar::ByteArray>(3);
        if(reader.readFixSize(buffer, size) == size) {
            buffer->setPosition(0);
            received = buffer->toString() == payload;
        }
    });
    io.schedule([&]() {
        sylar::SocketStream writer(std::make_shared<PairSocket>(pair[1]));
        auto buffer = std::make_shared<sylar::ByteArray>(4);
        buffer->write(payload.data(), payload.size());
        buffer->setPosition(0);
        sent = writer.writeFixSize(buffer, size) == size && buffer->getReadSize() == 0;
    });
    io.stop();

    if(!sent || !received) {
        std::cerr << "ByteArray transfer over SocketStream failed\n";
        return 1;
    }
    return 0;
}
