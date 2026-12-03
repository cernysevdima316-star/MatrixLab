#pragma once
#include <windows.h>
#include <string>

class ConsoleService {
public:
    static void init();
    static void hideCursor();
    static void setCursorPosition(int x, int y);
    static void setColor(WORD color);
    static void getConsoleSize(int& width, int& height);
    static void clearScreen();
    static char getRandomChar();
    static WORD getRandomColor();
};