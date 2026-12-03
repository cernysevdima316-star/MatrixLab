#include "AppManager.h"
#include "ConsoleService.h"
#include "Line.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include <algorithm>
#include <windows.h>

AppManager::AppManager() : frequency(3), speed(10), lineLength(10), epilepsy(false) {}

void AppManager::printHelp() {
    std::cout << "Использование: matrix.exe [frequency] [speed] [length] [epilepsy]\n"
        << "  frequency - частота линий (1 - 30 линий/сек)\n"
        << "  speed     - скорость линий (1 - 30 символов/сек)\n"
        << "  length    - длина линий (1 - 30 символов)\n"
        << "  epilepsy  - режим эпилепсии (Y или N)\n\n"
        << "Пример:\n"
        << "  matrix.exe 3 23 8 Y\n"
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

    if (argc != 5) return false; // Теперь ожидаем 4 параметра

    try {
        int f = std::stoi(argv[1]);
        int s = std::stoi(argv[2]);
        int l = std::stoi(argv[3]);
        std::string epStr = argv[4];

        if (f < 1 || f > 30 || s < 1 || s > 30 || l < 1 || l > 30) return false;

        if (epStr == "Y" || epStr == "y") epilepsy = true;
        else if (epStr == "N" || epStr == "n") epilepsy = false;
        else return false;

        frequency = f;
        speed = s;
        lineLength = l;
        return true;
    }
    catch (...) {
        return false;
    }
}

void AppManager::readInteractive() {
    std::cout << "==== Настройка параметров 'Матрицы' ====\n";

    while (true) {
        std::cout << "Введите частоту появления линий (1 - 30): ";
        if (std::cin >> frequency && frequency >= 1 && frequency <= 30) break;
        std::cout << "Ошибка! Частота должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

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
        if (std::cin >> choice) {
            choice = static_cast<char>(std::toupper(choice));
            if (choice == 'Y') { epilepsy = true; break; }
            if (choice == 'N') { epilepsy = false; break; }
        }
        std::cout << "Ошибка! Введите Y или N.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }
    ConsoleService::clearScreen();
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
    std::uniform_int_distribution<> timeDist(0, 999); // От 0 до 1000 мс

    std::vector<std::unique_ptr<Line>> activeLines;
    std::vector<int> spawnTimes;

    auto startTime = std::chrono::steady_clock::now();
    int currentSecond = -1;

    while (true) {
        auto now = std::chrono::steady_clock::now();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count();

        int currentSec = elapsedMs / 1000;
        int msInCurrentSec = elapsedMs % 1000;

        // 1. Раз в секунду генерируем расписание появления линий
        if (currentSec != currentSecond) {
            spawnTimes.clear();
            for (int i = 0; i < frequency; ++i) {
                spawnTimes.push_back(timeDist(gen));
            }
            std::sort(spawnTimes.begin(), spawnTimes.end()); // Сортируем по времени
            currentSecond = currentSec;
        }

        // 2. Спавним линии, если пришло их время
        while (!spawnTimes.empty() && spawnTimes.front() <= msInCurrentSec) {
            spawnTimes.erase(spawnTimes.begin());
            int randomColumn = colDist(gen);
            activeLines.push_back(std::make_unique<Line>(randomColumn, lineLength, epilepsy));
        }

        // 3. Обновляем и рисуем все активные линии
        for (auto& line : activeLines) {
            line->update(elapsedMs, speed, height);
            line->draw(height);
        }

        // 4. Удаляем линии, которые ушли за экран
        activeLines.erase(
            std::remove_if(activeLines.begin(), activeLines.end(),
                [height](const std::unique_ptr<Line>& l) { return l->isFinished(height); }),
            activeLines.end()
        );

        // Ограничение FPS (около 60 кадров в секунду), чтобы не грузить процессор на 100%
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}