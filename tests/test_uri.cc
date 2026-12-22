#include "hilar/uri.h"
#include <iostream>

int main(int argc, char** argv) {
    //hilar::Uri::ptr uri = hilar::Uri::Create("http://example.com/test/uri?id=100&name=hilar#frg");
    //hilar::Uri::ptr uri = hilar::Uri::Create("http://admin@example.com/test/中文/uri?id=100&name=hilar&vv=中文#frg中文");
    hilar::Uri::ptr uri = hilar::Uri::Create("http://admin@localhost");
    //hilar::Uri::ptr uri = hilar::Uri::Create("http://example.com/test/uri");
    std::cout << uri->toString() << std::endl;
    auto addr = uri->createAddress();
    std::cout << *addr << std::endl;
    return 0;
}
