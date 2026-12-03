#pragma once

class Figure {
public:
    virtual ~Figure() = default;

    // движение, расширение взрыва
    virtual void update(int screenHeight) = 0;

    // Метод отрисовки
    virtual void draw() = 0;

    // Проверка, жива ли фигура 
    virtual bool isAlive(int screenHeight) const = 0;
};