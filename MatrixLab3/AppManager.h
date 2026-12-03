#pragma once
#include <windows.h>
#include <vector>
#include <memory>
#include "Line.h"
#include "Explosion.h"
#include "Figure.h"

class AppManager {
private:
    int frequency;    // Частота генерации (1 - 30 линий/сек)
    int speed;        // Скорость (1 - 30 символов/сек)
    int lineLength;   // Длина линий (1 - 30 символов)
    bool epilepsy;    // Флаг режима эпилепсии (Y/N)

    // Добавьте это в private:
    int explodeProb;  // Вероятность взрыва (1-1000)
    int minRadius;    // Мин. радиус взрыва (1-10)
    int maxRadius;    // Макс. радиус взрыва (1-10)

    void printHelp();
    bool parseCLI(int argc, char* argv[]);
    void readInteractive();

public:
    AppManager();
    void init(int argc, char* argv[]);
    void run();
};