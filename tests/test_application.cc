#include "hilar/application.h"

int main(int argc, char** argv) {
    hilar::Application app;
    if(app.init(argc, argv)) {
        return app.run();
    }
    return 0;
}
