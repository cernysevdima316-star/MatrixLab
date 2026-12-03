#include "Line.h"
#include "ConsoleService.h"
#include <iostream>

Line::Line(int col, int len, bool ep)
    : column(col), length(len), epilepsy(ep), headY(0), lastUpdateTime(0) {

    if (epilepsy) {
        lineBaseColor = ConsoleService::getRandomColor();
    }
    else {
        lineBaseColor = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    }
}

void Line::update(long long currentTimeMs, int speed, int screenHeight) {
    if (lastUpdateTime == 0) {
        lastUpdateTime = currentTimeMs;
    }

    // Время на 1 шаг (в миллисекундах)
    long long timePerStep = 1000 / speed;

    // Пока прошло достаточно времени, двигаем голову вниз
    while (currentTimeMs - lastUpdateTime >= timePerStep) {
        lastUpdateTime += timePerStep;
        headY++;
    }
}

void Line::draw(int screenHeight) {
    // 1. Отрисовываем новый случайный символ на позиции головы
    if (headY >= 0 && headY < screenHeight) {
        // Используем цвет, который был задан ОДИН РАЗ в конструкторе для всей линии
        Symbol headSymbol(ConsoleService::getRandomChar(), lineBaseColor);

        ConsoleService::setCursorPosition(column, headY);
        ConsoleService::setColor(headSymbol.getColor());
        std::cout << headSymbol.getValue() << std::flush;
    }

    // 2. Затираем символ в хвосте
    int tailY = headY - length;
    if (tailY >= 0 && tailY < screenHeight) {
        ConsoleService::setCursorPosition(column, tailY);
        ConsoleService::setColor(FOREGROUND_GREEN); // Сброс цвета
        std::cout << ' ' << std::flush;
    }
}

bool Line::isFinished(int screenHeight) const {
    // Линия считается завершенной, когда ее хвост ушел за нижнюю границу экрана
    return (headY - length) >= screenHeight;
}