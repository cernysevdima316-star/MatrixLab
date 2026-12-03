#include "Explosion.h"
#include "ConsoleService.h"
#include <cmath>
#include <iostream>

Explosion::Explosion(int cx, int cy, int minRadius, int maxR)
    : centerX(cx), centerY(cy), currentRadius(minRadius), maxRadius(maxR), finished(false) {
    currentColor = ConsoleService::getRandomColor();
    lastUpdateTime = std::chrono::steady_clock::now();
    generateParticles();
}

void Explosion::generateParticles() {
    particles.clear();
    if (currentRadius == 0) return;


    // Ищем точки на расстоянии 1 от радиуса, чтобы кольцо было плотным.
    for (int y = -currentRadius; y <= currentRadius; ++y) {
        for (int x = -currentRadius * 2; x <= currentRadius * 2; ++x) {
            double realX = x / 2.0;
            double dist = std::sqrt(realX * realX + y * y);

            if (dist > currentRadius - 1.0 && dist <= currentRadius) {
                particles.push_back({ x, y, ConsoleService::getRandomChar() });
            }
        }
    }
}

void Explosion::eraseParticles() {
    int width, height;
    ConsoleService::getConsoleSize(width, height);

    for (auto& p : particles) {
        int px = centerX + p.x;
        int py = centerY + p.y;
        if (px >= 0 && px < width && py >= 0 && py < height) {
            ConsoleService::setCursorPosition(px, py);
            std::cout << ' ' << std::flush; 
        }
    }
}

void Explosion::update(int screenHeight) {
    if (currentRadius >= maxRadius) {
        if (!finished) {
            eraseParticles(); // Полностью стираем взрыв, когда он догорел
            finished = true;
        }
        return;
    }

    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastUpdateTime).count();

    // Скорость 2 символа в секунду = 1 шаг каждые 500 мс
    if (elapsed >= 500) {
        eraseParticles(); // Стереть старый круг
        currentRadius++;
        currentColor = ConsoleService::getRandomColor(); // Новый цвет
        generateParticles(); // Сгенерировать новый круг
        lastUpdateTime = now;
    }
}

void Explosion::draw() {
    if (finished) return;

    int width, height;
    ConsoleService::getConsoleSize(width, height);
    ConsoleService::setColor(currentColor);

    for (auto& p : particles) {
        int px = centerX + p.x;
        int py = centerY + p.y;
        if (px >= 0 && px < width && py >= 0 && py < height) {
            ConsoleService::setCursorPosition(px, py);
            std::cout << p.symbol << std::flush;
        }
    }
}

bool Explosion::isAlive(int screenHeight) const {
    return !finished;
}