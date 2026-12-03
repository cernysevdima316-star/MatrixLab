#include "AppManager.h"
#include "ConsoleService.h"
#include "Line.h"
#include <iostream>
#include <string>
#include <memory>
#include <thread>
#include <chrono>
#include <random>
#include <cctype>

AppManager::AppManager() : speed(10), lineLength(10), epilepsy(false) {}

void AppManager::printHelp() {
    std::cout << "Использование: matrix.exe [speed] [length] [epilepsy]\n"
        << "  speed    - скорость линий (1 - 30 символов/сек)\n"
        << "  length   - длина линий (1 - 30 символов)\n"
        << "  epilepsy - режим эпилепсии (Y или N)\n\n"
        << "Пример:\n"
        << "  matrix.exe 23 8 Y\n"
        << "  matrix.exe --help или /?\n";
}

bool AppManager::parseCLI(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "/?") {
            printHelp();
            exit(0);
        }
    }

    if (argc != 4) return false;

    try {
        int s = std::stoi(argv[1]);
        int l = std::stoi(argv[2]);
        std::string epStr = argv[3];

        if (s < 1 || s > 30 || l < 1 || l > 30) return false;

        if (epStr == "Y" || epStr == "y") epilepsy = true;
        else if (epStr == "N" || epStr == "n") epilepsy = false;
        else return false;

        speed = s;
        lineLength = l;
        return true;
    }
    catch (...) {
        return false;
    }
}

void AppManager::readInteractive() {
    std::cout << "=== Настройка параметров 'Матрицы' ===\n";

    while (true) {
        std::cout << "Введите скорость линий (1 - 30): ";
        if (std::cin >> speed && speed >= 1 && speed <= 30) break;
        std::cout << "Ошибка! Скорость должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    while (true) {
        std::cout << "Введите длину линий (1 - 30): ";
        if (std::cin >> lineLength && lineLength >= 1 && lineLength <= 30) break;
        std::cout << "Ошибка! Длина должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    while (true) {
        std::cout << "Включить режим эпилепсии? (Y/N): ";
        char choice;
        std::cin >> choice;
        choice = static_cast<char>(std::toupper(choice));
        if (choice == 'Y') { epilepsy = true; break; }
        if (choice == 'N') { epilepsy = false; break; }
        std::cout << "Ошибка! Введите Y или N.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
}

void AppManager::init(int argc, char* argv[]) {
    ConsoleService::init();

    if (argc > 1) {
        if (!parseCLI(argc, argv)) {
            std::cout << "Некорректные аргументы командной строки.\n\n";
            printHelp();
            exit(1);
        }
    }
    else {
        readInteractive();
    }
}

void AppManager::run() {
    ConsoleService::clearScreen();

    int width, height;
    ConsoleService::getConsoleSize(width, height);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colDist(0, width - 1);

    int delayMs = 1000 / speed;
    std::unique_ptr<Line> currentLine = nullptr;

    // Используем системные часы
    auto nextFrameTime = std::chrono::steady_clock::now();

    while (true) {
        if (!currentLine || currentLine->isFinished(height)) {
            int randomColumn = colDist(gen);
            currentLine = std::make_unique<Line>(randomColumn, lineLength, epilepsy);
        }

        currentLine->step(height);

        // Прибавляем идеальное время кадра и ждем строго до этой отметки
        nextFrameTime += std::chrono::milliseconds(delayMs);
        std::this_thread::sleep_until(nextFrameTime);
    }
}