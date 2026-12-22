#include "hilar/module.h"
#include "hilar/singleton.h"
#include <iostream>

class A {
public:
    A() {
        std::cout << "A::A " << this << std::endl;
    }

    ~A() {
        std::cout << "A::~A " << this << std::endl;
    }

};

class MyModule : public hilar::Module {
public:
    MyModule()
        :Module("hello", "1.0", "") {
        //hilar::Singleton<A>::GetInstance();
    }

    bool onLoad() override {
        hilar::Singleton<A>::GetInstance();
        std::cout << "-----------onLoad------------" << std::endl;
        return true;
    }

    bool onUnload() override {
        hilar::Singleton<A>::GetInstance();
        std::cout << "-----------onUnload------------" << std::endl;
        return true;
    }

    bool onServerReady() override {
        registerService("http", "example.com", "blog");
        return true;
    }
};

extern "C" {

hilar::Module* CreateModule() {
    hilar::Singleton<A>::GetInstance();
    std::cout << "=============CreateModule=================" << std::endl;
    return new MyModule;
}

void DestoryModule(hilar::Module* ptr) {
    std::cout << "=============DestoryModule=================" << std::endl;
    delete ptr;
}

}
