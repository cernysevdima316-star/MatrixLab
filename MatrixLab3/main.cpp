#include "AppManager.h"

int main(int argc, char* argv[]) {
    AppManager app;
    app.init(argc, argv);
    app.run();
    return 0;
} 