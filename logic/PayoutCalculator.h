#pragma once

#include <array>
#include "logic/Reel.h"
#include "logic/Symbol.h"

// The middle symbol of each reel
// By using the name "MiddleRow" we avoid having to rewrite std::array<Symbol, REEL_COUNT>
using MiddleRow = std::array<Symbol, REEL_COUNT>;

inline constexpr int TWO_CHERRIES_MULTIPLIER = 1;

// Multiplier paid by three identical symbols (0 for NONE).
int tripleMultiplier(Symbol symbol);

// The middle symbol of each reel; top and bottom are ignored.
MiddleRow getMiddleRow(const Grid& grid);

bool isThreeOfAKind(const MiddleRow& row);

bool hasExactlyTwoCherries(const MiddleRow& row);

// Payout of a middle row. A NONE in the row pays 0.
// Throws std::invalid_argument if bet <= 0.
int getPayout(const MiddleRow& row, int bet);