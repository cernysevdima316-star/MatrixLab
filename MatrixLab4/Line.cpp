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
    if (lastUpdateTime == 0) lastUpdateTime = currentTimeMs;

    long long timePerStep = 1000 / speed;

    while (currentTimeMs - lastUpdateTime >= timePerStep) {
        lastUpdateTime += timePerStep;
        headY++;

        // Добавляем новый символ в голову
        body.addEnd(Symbol(ConsoleService::getRandomChar(), lineBaseColor));

        // Если линия стала длиннее заданной удаляем самый старый символ
        if (body.size() > length) {
            body.removeAt(0);
        }
    }
}

void Line::draw(int screenHeight) {
    // Отрисовываем голову
    if (headY >= 0 && headY < screenHeight && !body.isEmpty()) {
        // Берем последний символ из списка
        Symbol& headSym = body.get(body.size() - 1);

        ConsoleService::setCursorPosition(column, headY);
        ConsoleService::setColor(headSym.getColor());
        std::cout << headSym.getValue() << std::flush;
    }

    // Затираем хвост
    int tailY = headY - length;
    if (tailY >= 0 && tailY < screenHeight) {
        ConsoleService::setCursorPosition(column, tailY);
        ConsoleService::setColor(FOREGROUND_GREEN);
        std::cout << ' ' << std::flush;
    }
}

bool Line::isFinished(int screenHeight) const {
    return (headY - length) >= screenHeight;
}