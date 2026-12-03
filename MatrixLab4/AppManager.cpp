#include "AppManager.h"
#include "ConsoleService.h"
#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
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

    if (argc != 5) return false;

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
    std::uniform_int_distribution<> timeDist(0, 999);

    // кастомные контейнеры
    LinkedList<Line*> activeLines;
    ArrayList<int> spawnTimes; // хранение миллисекундных дат

    auto startTime = std::chrono::steady_clock::now();
    int currentSecond = -1;

    while (true) {
        auto now = std::chrono::steady_clock::now();
        auto elapsedMs = std::chrono::duration_cast<std::chrono::milliseconds>(now - startTime).count();

        int currentSec = elapsedMs / 1000;
        int msInCurrentSec = elapsedMs % 1000;

        // Раз в секунду генерируем расписание
        if (currentSec != currentSecond) {
            spawnTimes = ArrayList<int>(); // Очистка самописного списка
            for (int i = 0; i < frequency; ++i) {
                spawnTimes.addEnd(timeDist(gen));
            }

            // Сортировка
            for (int i = 0; i < spawnTimes.size() - 1; ++i) {
                for (int j = 0; j < spawnTimes.size() - i - 1; ++j) {
                    if (spawnTimes.get(j) > spawnTimes.get(j + 1)) {
                        int temp = spawnTimes.get(j);
                        spawnTimes.get(j) = spawnTimes.get(j + 1);
                        spawnTimes.get(j + 1) = temp;
                    }
                }
            }
            currentSecond = currentSec;
        }

        // Спавним линии 
        while (!spawnTimes.isEmpty() && spawnTimes.get(0) <= msInCurrentSec) {
            spawnTimes.removeAt(0); // Удаляем прошедшее время
            int randomColumn = colDist(gen);
            activeLines.addEnd(new Line(randomColumn, lineLength, epilepsy));
        }

        // Обновляем и рисуем
        for (int i = 0; i < activeLines.size(); ++i) {
            activeLines.get(i)->update(elapsedMs, speed, height);
            activeLines.get(i)->draw(height);
        }

        // Удаляем линии
        // Идем с конца, чтобы удаление не сбивало индексы
        for (int i = activeLines.size() - 1; i >= 0; --i) {
            if (activeLines.get(i)->isFinished(height)) {
                delete activeLines.get(i); // Очищаем память
                activeLines.removeAt(i);
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }
}