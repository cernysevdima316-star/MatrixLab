#pragma once
#include <windows.h>
#include "Figure.h" // Подключаем базовый класс

class Line : public Figure {
private:
    int column;         // Позиция по горизонтали (X)
    int headY;          // Позиция головы линии по вертикали (Y)
    int length;         // Заданная длина линии
    WORD lineBaseColor; // Цвет всей линии
    bool epilepsy;      // Флаг режима эпилепсии

    void step(int screenHeight); // Внутренний метод шага анимации

public:
    Line(int col, int len, bool ep);

    // Переопределяем методы абстрактного класса
    void update(int screenHeight) override;
    void draw() override {} // Линия рисуется  в update 
    bool isAlive(int screenHeight) const override;

    
    void shrink() { if (length > 0) length--; } // Уменьшить длину
    int getColumn() const { return column; }
    int getHeadY() const { return headY; }
};