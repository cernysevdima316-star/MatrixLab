#pragma once
#include <vector>
#include <memory>

class AppManager {
private:
    int frequency;  // Новый параметр: частота генерации (1-30)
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