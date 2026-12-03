#include "AppManager.h"
#include "ConsoleService.h"
#include <iostream>
#include <string>
#include <random>
#include <thread>
#include <chrono>
#include <algorithm>
#include <cctype>

AppManager::AppManager()
    : frequency(3), speed(10), lineLength(10), epilepsy(false),
    explodeProb(50), minRadius(1), maxRadius(5) {
}


void AppManager::printHelp() {
    std::cout << "Использование: matrix.exe [frequency] [speed] [length] [epilepsy] [prob] [min_rad] [max_rad]\n"
        << "  frequency - частота появления линий (1 - 30 линий/сек)\n"
        << "  speed     - скорость линий (1 - 30 символов/сек)\n"
        << "  length    - длина линий (1 - 30 символов)\n"
        << "  epilepsy  - режим эпилепсии (Y или N)\n\n"
        << "Пример:\n"
        << "  matrix.exe 3 23 8 Y\n"
        << "  matrix.exe --help или /?\n"
        << "  prob      - вероятность взрыва линии (1 - 1000)\n"
        << "  min_rad   - минимальный радиус взрыва (1 - 10)\n"
        << "  max_rad   - максимальный радиус взрыва (1 - 10, >= min_rad)\n\n"
        << "Пример:\n"
        << "  matrix.exe 3 23 8 Y 100 1 5\n";
}

bool AppManager::parseCLI(int argc, char* argv[]) {
    if (argc == 2) {
        std::string arg = argv[1];
        if (arg == "--help" || arg == "/?") {
            printHelp();
            exit(0);
        }
    }

    if (argc != 8) return false;

    try {
        int f = std::stoi(argv[1]);
        int s = std::stoi(argv[2]);
        int l = std::stoi(argv[3]);
        std::string epStr = argv[4];
        int prob = std::stoi(argv[5]);
        int minR = std::stoi(argv[6]);
        int maxR = std::stoi(argv[7]);

        if (f < 1 || f > 30 || s < 1 || s > 30 || l < 1 || l > 30) return false;
        if (prob < 1 || prob > 1000) return false;
        if (minR < 1 || minR > 10) return false;
        if (maxR < 1 || maxR > 10 || maxR < minR) return false;

        if (epStr == "Y" || epStr == "y") epilepsy = true;
        else if (epStr == "N" || epStr == "n") epilepsy = false;
        else return false;

        frequency = f;
        speed = s;
        lineLength = l;
        explodeProb = prob;
        minRadius = minR;
        maxRadius = maxR;
        return true;
    }
    catch (...) {
        return false;
    }
}

void AppManager::readInteractive() {
    std::cout << "=== Настройка параметров 'Матрицы' (Лаба №3) ===\n";

    // Ввод частоты
    while (true) {
        std::cout << "Введите частоту генерации линий (1 - 30): ";
        if (std::cin >> frequency && frequency >= 1 && frequency <= 30) break;
        std::cout << "Ошибка! Частота должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    // Ввод скорости
    while (true) {
        std::cout << "Введите скорость линий (1 - 30): ";
        if (std::cin >> speed && speed >= 1 && speed <= 30) break;
        std::cout << "Ошибка! Скорость должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    // Ввод длины
    while (true) {
        std::cout << "Введите длину линий (1 - 30): ";
        if (std::cin >> lineLength && lineLength >= 1 && lineLength <= 30) break;
        std::cout << "Ошибка! Длина должна быть числом от 1 до 30.\n";
        std::cin.clear();
        std::cin.ignore(10000, '\n');
    }

    // Ввод флага эпилепсии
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

        // Ввод вероятности взрыва
    while (true) {
        std::cout << "Введите вероятность взрыва линии (1 - 1000): ";
        if (std::cin >> explodeProb && explodeProb >= 1 && explodeProb <= 1000) break;
        std::cout << "Ошибка! Введите число от 1 до 1000.\n";
        std::cin.clear(); std::cin.ignore(10000, '\n');
    }

    // Ввод минимального радиуса
    while (true) {
        std::cout << "Введите минимальный радиус взрыва (1 - 10): ";
        if (std::cin >> minRadius && minRadius >= 1 && minRadius <= 10) break;
        std::cout << "Ошибка! Введите число от 1 до 10.\n";
        std::cin.clear(); std::cin.ignore(10000, '\n');
    }

    // Ввод максимального радиуса
    while (true) {
        std::cout << "Введите максимальный радиус взрыва (" << minRadius << " - 10): ";
        if (std::cin >> maxRadius && maxRadius >= minRadius && maxRadius <= 10) break;
        std::cout << "Ошибка! Введите число от " << minRadius << " до 10.\n";
        std::cin.clear(); std::cin.ignore(10000, '\n');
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

// Структура для хранения информации о запланированном появлении линии внутри текущей секунды
struct ScheduledLine {
    int spawnDelayMs; // Задержка от начала секунды (0 - 1000 мс)
    int column;       // Колонка появления
    bool spawned;     // Флаг: появилась ли уже линия
};

void AppManager::run() {
    ConsoleService::clearScreen();

    int width, height;
    ConsoleService::getConsoleSize(width, height);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> colDist(0, width - 1);
    std::uniform_int_distribution<> delayDist(0, 1000);

    std::uniform_int_distribution<> chanceDist(1, 1000);

    // Шаг анимации линий привязан к скорости
    int frameDelayMs = 1000 / speed;

    //  Вектор абстрактных фигур 
    std::vector<std::unique_ptr<Figure>> activeFigures;
    std::vector<ScheduledLine> currentSecondQueue;


    // Функция генерации расписания появления линий на каждую секунду
    auto generateSecondSchedule = [&]() {
        currentSecondQueue.clear();
        for (int i = 0; i < frequency; ++i) {
            ScheduledLine sl{};
            sl.spawnDelayMs = delayDist(gen); // случайный промежуток от 0 до 1000 мс
            sl.column = colDist(gen);
            sl.spawned = false;
            currentSecondQueue.push_back(sl);
        }
        // Сортируем по времени задержки для последовательного старта
        std::sort(currentSecondQueue.begin(), currentSecondQueue.end(),
            [](const ScheduledLine& a, const ScheduledLine& b) {
                return a.spawnDelayMs < b.spawnDelayMs;
            });
        };

    auto secondStart = std::chrono::steady_clock::now();
    generateSecondSchedule();
    auto nextFrameTime = std::chrono::steady_clock::now();

    while (true) {
        auto now = std::chrono::steady_clock::now();

        // Проверяем не прошла ли секунда
        auto elapsedSec = std::chrono::duration_cast<std::chrono::milliseconds>(now - secondStart).count();
        if (elapsedSec >= 1000) {
            secondStart = now;
            elapsedSec = 0;
            generateSecondSchedule();
        }

        // Спавним новые линии
        for (auto& item : currentSecondQueue) {
            if (!item.spawned && elapsedSec >= item.spawnDelayMs) {
            
                activeFigures.push_back(std::make_unique<Line>(item.column, lineLength, epilepsy));
                item.spawned = true;
            }
        }

        
        for (auto& fig : activeFigures) {
            fig->update(height);
        }


        std::vector<std::unique_ptr<Explosion>> newExplosions;

        // Проверка на взрыв для каждой Линии
        for (auto& fig : activeFigures) {
            Line* line = dynamic_cast<Line*>(fig.get());
            if (line && line->isAlive(height)) {
                int chance = chanceDist(gen);
                if (chance <= explodeProb) {
                    // Создаем взрыв и кладем во временный вектор
                    newExplosions.push_back(std::make_unique<Explosion>(
                        line->getColumn(), line->getHeadY(), minRadius, maxRadius
                    ));
                    line->shrink();
                }
            }
        }

        // добавляем взрывы в общий список
        for (auto& newExp : newExplosions) {
            activeFigures.push_back(std::move(newExp));
        }

        // Отрисовка всех фигур
        for (auto& fig : activeFigures) {
            fig->draw();
        }

        // Удаление мертвых фигур (и линий, и взрывов)
        activeFigures.erase(
            std::remove_if(activeFigures.begin(), activeFigures.end(),
                [height](const std::unique_ptr<Figure>& fig) {
                    return !fig->isAlive(height);
                }),
            activeFigures.end()
        );

        // Тайминг кадра
        nextFrameTime += std::chrono::milliseconds(frameDelayMs);
        std::this_thread::sleep_until(nextFrameTime);
    }
}


    