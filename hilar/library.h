#ifndef __HILAR_LIBRARY_H__
#define __HILAR_LIBRARY_H__

#include <memory>
#include "module.h"

namespace hilar {

class Library {
public:
    static Module::ptr GetModule(const std::string& path);
};

}

#endif
