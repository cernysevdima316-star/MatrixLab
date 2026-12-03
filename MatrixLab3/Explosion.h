#pragma once
#include <windows.h>
#include "Figure.h"
#include <vector>
#include <chrono>

struct ExplosionParticle {
    int x, y;
    char symbol;
};

class Explosion : public Figure {
private:
    int centerX, centerY;
    int currentRadius;
    int maxRadius;
    WORD currentColor;
    bool finished;

    std::chrono::steady_clock::time_point lastUpdateTime;
    std::vector<ExplosionParticle> particles;

    void generateParticles();
    void eraseParticles();

public:
    Explosion(int cx, int cy, int minRadius, int maxR);

    void update(int screenHeight) override;
    void draw() override;
    bool isAlive(int screenHeight) const override;
};