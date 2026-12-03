#include "Line.h"
#include "ConsoleService.h"
#include "Symbol.h"
#include <iostream>

Line::Line(int col, int len, bool ep)
    : column(col), length(len), epilepsy(ep), headY(0) {
    if (epilepsy) {
        lineBaseColor = ConsoleService::getRandomColor();
    }
    else {
        lineBaseColor = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
}

void Line::update(int screenHeight) {
    step(screenHeight);
}

void Line::step(int screenHeight) {
    // 1. Отрисовываем новый символ на позиции головы
    if (headY >= 0 && headY < screenHeight) {
        Symbol headSymbol(ConsoleService::getRandomChar(), lineBaseColor);
        ConsoleService::setCursorPosition(column, headY);
        ConsoleService::setColor(headSymbol.getColor());
        std::cout << headSymbol.getValue() << std::flush;
    }

    // 2. Затираем символ в хвосте
    int tailY = headY - length;
    // чтобы линия не стирала свою же голову
    if (tailY >= 0 && tailY < screenHeight && tailY != headY) {
        ConsoleService::setCursorPosition(column, tailY);
        std::cout << ' ' << std::flush;
    }

    headY++;
}

bool Line::isAlive(int screenHeight) const {
    // Линия мертва, если её длина стала 0 (полностью уничтожена) 
    // ИЛИ если её хвост ушел за нижний край экрана
    return (length > 0) && !((headY - length) >= screenHeight);
}