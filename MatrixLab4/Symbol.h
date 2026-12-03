#pragma once
#include <windows.h>

class Symbol {
private:
    char value;
    WORD color;

public:
  
    Symbol(char v, WORD c);
    char getValue() const;
    WORD getColor() const;
};