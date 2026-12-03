#include "Symbol.h"

Symbol::Symbol(char v, WORD c) : value(v), color(c) {}

char Symbol::getValue() const {
    return value;
}

WORD Symbol::getColor() const {
    return color;
}