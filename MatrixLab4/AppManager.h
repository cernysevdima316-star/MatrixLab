#pragma once
#include "MyContainers.h"
#include "Line.h"

class AppManager {
private:
    int frequency;
    int speed;
    int lineLength;
    bool epilepsy;

    void printHelp();
    bool parseCLI(int argc, char* argv[]);
    void readInteractive();
    void printError();

public:
    AppManager();
    void init(int argc, char* argv[]);
    void run();
};