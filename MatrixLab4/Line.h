#pragma once
#include "Symbol.h"
#include "MyContainers.h"

class Line {
private:
    int column;
    int length;
    bool epilepsy;
    int headY;
    WORD lineBaseColor;
    long long lastUpdateTime;

    // для хранения символов линии
    LinkedList<Symbol> body;

public:
    Line(int col, int len, bool ep);
    void update(long long currentTimeMs, int speed, int screenHeight);
    void draw(int screenHeight);
    bool isFinished(int screenHeight) const;
};