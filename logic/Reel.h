#pragma once

#include "Symbol.h"

#include <vector>

struct VisibleSymbols
{
    Symbol top;
    Symbol middle;
    Symbol bottom;
};

// The fixed strip shared by the three reels (REEL_LENGTH symbols).
constexpr int REEL_LENGTH = 20;

const std::vector<Symbol>& getReel();

// Symbols seen in the window when the reel stops on "position".
// The strip wraps around. Throws std::out_of_range if position is not in [0, reel.size() - 1].
VisibleSymbols getVisibleSymbols(const std::vector<Symbol>& reel, int position);

