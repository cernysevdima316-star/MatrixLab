#pragma once
#include <windows.h>

class Line {
private:
    int column;          // Позиция по горизонтали (X)
    int headY;           // Позиция головы линии по вертикали (Y)
    int length;          // Заданная длина линии
    WORD lineBaseColor;  // Цвет всей линии
    bool epilepsy;       // Флаг режима эпилепсии

public:
    Line(int col, int len, bool ep);

    // Сделать один шаг анимации (выползти на 1 символ и стереть хвост)
    void step(int screenHeight);

    // Проверка, ушла ли линия полностью за нижний край
    bool isFinished(int screenHeight) const;
};