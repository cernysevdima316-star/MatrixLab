#pragma once

class AppManager {
private:
    int speed;        // Скорость (1 - 30 символов в сек)
    int lineLength;   // Длина линий (1 - 30 символов)
    bool epilepsy;    // Флаг режима эпилепсии (Y/N)

    void printHelp();
    bool parseCLI(int argc, char* argv[]);
    void readInteractive();

public:
    AppManager();
    void init(int argc, char* argv[]);
    void run();
};