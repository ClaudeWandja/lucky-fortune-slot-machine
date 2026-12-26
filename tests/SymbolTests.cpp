#include <doctest/doctest.h>
#include "logic/Symbol.h"

TEST_CASE("Symbol: last symbol is NONE")
{
    CHECK(static_cast<int>(Symbol::NONE) == SYMBOL_COUNT);
}

TEST_CASE("Symbol: symbolToString gives the right names")
{
    CHECK(symbolToString(Symbol::BELL) == "Bell");
    CHECK(symbolToString(Symbol::CHERRY) == "Cherry");
    CHECK(symbolToString(Symbol::DIAMOND) == "Diamond");
    CHECK(symbolToString(Symbol::GRAPE) == "Grape");
    CHECK(symbolToString(Symbol::LEMON) == "Lemon");
    CHECK(symbolToString(Symbol::SEVEN) == "Seven");

}

TEST_CASE("Symbol: every valid index gives a valid symbol")
{
    for (int i = 0; i < SYMBOL_COUNT; i++)
    {
        CAPTURE(i);
        CHECK(symbolFromIndex(i) != Symbol::NONE);
    }
}