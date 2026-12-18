#ifndef __SYLAR_APPLICATION_H__
#define __SYLAR_APPLICATION_H__

namespace sylar {

class Application {
public:
    bool init(int argc, char** argv);
    int run();

private:
    bool startServers();
};

}

#endif
