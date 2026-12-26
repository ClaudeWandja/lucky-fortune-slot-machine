#include "logic/Symbol.h"

Symbol symbolFromIndex(int index)
{
    switch (index)
    {
    case 0:
        return Symbol::BELL;
    case 1:
        return Symbol::CHERRY;
    case 2:
        return Symbol::DIAMOND;
    case 3:
        return Symbol::GRAPE;
    case 4:
        return Symbol::LEMON;
    case 5:
        return Symbol::SEVEN;
    default:
        return Symbol::NONE;
    }
}

std::string symbolToString(Symbol symbol)
{
    switch (symbol)
    {
    case Symbol::BELL:
        return "Bell";
    case Symbol::CHERRY:
        return "Cherry";
    case Symbol::DIAMOND:
        return "Diamond";
    case Symbol::GRAPE:
        return "Grape";
    case Symbol::LEMON:
        return "Lemon";
    case Symbol::SEVEN:
        return "Seven";
    default:
        return "Invalid symbol";
    }
}
