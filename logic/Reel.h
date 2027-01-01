#pragma once

#include "logic/Symbol.h"
#include <vector>

struct VisibleSymbols
{
    Symbol top = Symbol::NONE;
    Symbol middle = Symbol::NONE;
    Symbol bottom = Symbol::NONE;
};

// The fixed strip shared by the three reels (REEL_LENGTH symbols).
inline constexpr int REEL_LENGTH = 20;

// The fixed number of reels in the game
inline constexpr int REEL_COUNT = 3;

const std::vector<Symbol>& getReel();

// Symbols seen in the window when the reel stops on "position".
// The strip wraps around. Throws std::out_of_range if position is not in [0, reel.size() - 1].
VisibleSymbols getVisibleSymbols(const std::vector<Symbol>& reel, int position);

// Symbol table for a reel displayed on screen
// By using the name "Grid" we avoid having to rewrite std::array<VisibleSymbols, REEL_COUNT>
using Grid = std::array<VisibleSymbols, REEL_COUNT>;