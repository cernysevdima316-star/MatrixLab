#pragma once

#include <windows.h>

class Symbol {
private:
    char value;
    WORD color;

public:
    // Конструктор по умолчанию (если ничего не передать, символ будет пробелом зеленого цвета)
    Symbol(char val = ' ', WORD col = FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    char getValue() const;
    WORD getColor() const;
    void regenerate();
};