#include "logic/PayoutCalculator.h"
#include <stdexcept>

int tripleMultiplier(Symbol symbol)
{
    switch (symbol)
    {
    case Symbol::CHERRY:
        return 8;
    case Symbol::LEMON:
        return 10;
    case Symbol::BELL:
        return 20;
    case Symbol::GRAPE:
        return 50;
    case Symbol::DIAMOND:
        return 100;
    case Symbol::SEVEN:
        return 250;
    default:
        return 0;
    }
	return 0;
}

MiddleRow getMiddleRow(const Grid& grid)
{
    MiddleRow row;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        row[i] = grid[i].middle;
    }

    return row;
}

bool isThreeOfAKind(const MiddleRow& row)
{
	return (row[0] == row[1] && row[1] == row[2]);

}

bool hasExactlyTwoCherries(const MiddleRow& row)
{
    int cherries = 0;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        if (row[i] == Symbol::CHERRY)
        {
            cherries++;
        }
    }

    return (cherries == 2);
}

int getPayout(const MiddleRow& row, int bet)
{
    if (bet <= 0)
    {
        throw std::invalid_argument("The bet must be greater than 0");
    }

    for (Symbol s : row)
    {
        if (s == Symbol::NONE)
        {
            return 0;
        }
    }

    if (hasExactlyTwoCherries(row))
    {
        return bet * TWO_CHERRIES_MULTIPLIER;
    }

    if (isThreeOfAKind(row))
    {
        return bet * tripleMultiplier(row[0]);
    }

    return 0;
}
