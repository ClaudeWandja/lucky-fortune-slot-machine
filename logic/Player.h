#pragma once
#include <array>

// Money and statistics of one player. It knows nothing about reels or payouts.
struct Player
{
    int credits = 1000;          // current balance
    int bet = 10;                // bet for the next spin (always one of ALLOWED_BETS after a spin)
    int spins = 0;               // spins played (a spin is counted when its gain is collected)
    int winningSpins = 0;        // spins with a gain greater than 0
    int biggestGain = 0;         // biggest single gain so far
    long long totalBet = 0;      // sum of all bets paid
    long long totalWon = 0;      // sum of all gains collected
};

// Allowed bets, sorted in ascending order (front() is the smallest bet).
inline constexpr std::array<int, 4> ALLOWED_BETS = { 10, 20, 50, 100 };

// True if "value" is one of ALLOWED_BETS.
bool isAllowedBet(int value);

// Changes the bet for the next spin.
// Refused (returns false, nothing modified) if the value is not allowed
// or if the balance cannot cover it.
bool setBet(Player& player, int value);

// Pays the current bet: removes it from the balance and adds it to totalBet.
// Refused (returns false, nothing modified) if the bet is not an allowed value
// or if the balance is too low. Does not count the spin and does not change the bet.
bool placeBet(Player& player);

// Adds the gain of a spin to the balance and updates the statistics.
// A gain of 0 is valid: the spin is counted as played but not as winning.
// Must be called once per spin, after placeBet.
// Throws std::invalid_argument if the gain is negative (nothing modified).
void collectGain(Player& player, int gain);

// True if the player can no longer play: the balance is below the smallest allowed bet.
// Only meaningful after collectGain: right after placeBet the gain has not arrived yet.
bool isGameOver(const Player& player);

// Lowers the bet to the highest allowed bet the balance can cover, if the current bet is too high.
// Never raises the bet. If no allowed bet is affordable, the bet becomes the smallest one,
// so the bet is always an allowed value.
void lowerBetIfNeeded(Player& player);

// Puts the player back in its starting state (balance, bet and statistics).
void resetPlayer(Player& player);