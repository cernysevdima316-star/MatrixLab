#include "Line.h"
#include "ConsoleService.h"
#include "Symbol.h"
#include <iostream>

Line::Line(int col, int len, bool ep)
    : column(col), length(len), epilepsy(ep), headY(0) {

    if (epilepsy) {
        // случайный цвет задаётся для каждой отдельной линии в целом
        lineBaseColor = ConsoleService::getRandomColor();
    }
    else {
        lineBaseColor = FOREGROUND_GREEN | FOREGROUND_INTENSITY; // Классический зелёный
    }
}

void Line::step(int screenHeight) {
    // 1. Отрисовываем новый случайный символ на позиции головы линии
    if (headY >= 0 && headY < screenHeight) {
        Symbol headSymbol(ConsoleService::getRandomChar(), lineBaseColor);
        ConsoleService::setCursorPosition(column, headY);
        ConsoleService::setColor(headSymbol.getColor());
        std::cout << headSymbol.getValue() << std::flush;
    }

    // 2. Затираем символ в хвосте
    int tailY = headY - length;
    if (tailY >= 0 && tailY < screenHeight) {
        ConsoleService::setCursorPosition(column, tailY);
        std::cout << ' ' << std::flush;
    }

    headY++;
}

bool Line::isFinished(int screenHeight) const {
    return (headY - length) >= screenHeight;
}