#include "Symbol.h"
#include "ConsoleService.h"

Symbol::Symbol(char val, WORD col) : value(val), color(col) {}

char Symbol::getValue() const {
    return value;
}

WORD Symbol::getColor() const {
    return color;
}

void Symbol::regenerate() {
    // Обращаемся к ConsoleService, чтобы получить случайный символ
    value = ConsoleService::getRandomChar();
}