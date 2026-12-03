#include "ConsoleService.h"
#include <iostream>
#include <random>

void ConsoleService::init() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    hideCursor();
}

void ConsoleService::hideCursor() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void ConsoleService::setCursorPosition(int x, int y) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(hConsole, pos);
}

void ConsoleService::setColor(WORD color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void ConsoleService::getConsoleSize(int& width, int& height) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi)) {
        width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
    else {
        width = 80;
        height = 25;
    }
}

void ConsoleService::clearScreen() {
    system("cls");
}

char ConsoleService::getRandomChar() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_int_distribution<> dis(33, 126);
    return static_cast<char>(dis(gen));
}

WORD ConsoleService::getRandomColor() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    // Оставляем только яркие неоновые цвета (от 9 до 15), чтобы избежать искажений
    static std::uniform_int_distribution<> dis(9, 15);
    return static_cast<WORD>(dis(gen));
}