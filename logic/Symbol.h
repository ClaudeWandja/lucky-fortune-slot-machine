#pragma once
#include<iostream>

enum class Symbol
{
    BELL,
    CHERRY,
    DIAMOND,
    GRAPE,
    LEMON,
    SEVEN,
    NONE,        //  Invalid symbol. Must stay the LAST value: it is used to count the symbols.
};

inline const int SYMBOL_COUNT = 6;

Symbol symbolFromIndex (int index);

std::string symbolToString (Symbol symbol);

