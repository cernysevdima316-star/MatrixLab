#pragma once
#include <windows.h>
#include "Symbol.h"

class Line {
private:
    int column;
    int length;
    bool epilepsy;
    int headY;
    WORD lineBaseColor;
    long long lastUpdateTime; // Время последнего шага для скорости

public:
    Line(int col, int len, bool ep);

    // Обновление позиции на основе времени
    void update(long long currentTimeMs, int speed, int screenHeight);

    // Отрисовка (голова и хвост)
    void draw(int screenHeight);

    // Проверка, ушла ли линия за экран
    bool isFinished(int screenHeight) const;
};