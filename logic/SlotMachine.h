#pragma once

#include <array>
#include <random>

#include "logic/PayoutCalculator.h"
#include "logic/Player.h"
#include "logic/Reel.h"

// Everything the caller needs to know about one spin.
// If "accepted" is false, the other fields are meaningless: nothing happened.
struct SpinResult
{
    bool accepted = false;                    // false: the spin was refused and nothing was modified
    int bet = 0;                              // bet paid for this spin (the player's bet may be lowered afterwards)
    int gain = 0;                             // payout of this spin (0 for a losing spin)
    std::array<int, REEL_COUNT> positions{};  // stop position of each reel
    Grid grid{};                              // symbols visible in the window (one column per reel)
};

// One complete spin with stop positions chosen by the caller: no randomness inside,
// so the result can be predicted exactly.
// Order of the steps: check the positions, pay the bet, read the grid,
// compute the payout, collect the gain, lower the bet if needed.
// - Returns accepted == false if the bet cannot be paid (nothing is modified).
// - Throws std::out_of_range if a position is not on the reel. The positions are checked
//   BEFORE paying, so the player never loses a bet on a spin that cannot happen.
SpinResult plannedSpin(Player& player, const std::array<int, REEL_COUNT>& positions);

// A slot machine that draws its own stop positions.
class SlotMachine
{
public:
    // Seeded from std::random_device: a different sequence of spins at each launch.
    SlotMachine();

    // Fixed seed: the same seed always gives the same sequence of spins (used by the tests).
    explicit SlotMachine(unsigned int seed);

    // One spin with random positions: draws one position per reel, then calls plannedSpin.
    // The generator advances even when the spin is refused.
    SpinResult spin(Player& player);

private:
    std::mt19937 m_generator;
};