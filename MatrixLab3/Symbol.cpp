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
    //  получить случайный символ
    value = ConsoleService::getRandomChar();
}