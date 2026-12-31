#include "logic/Player.h"

#include <algorithm>
#include <stdexcept>

bool isAllowedBet(int value)
{
	return std::find(ALLOWED_BETS.begin(), ALLOWED_BETS.end(), value) != ALLOWED_BETS.end();
}

bool setBet(Player& player, int value)
{
	if (!isAllowedBet(value) || player.credits < value)
	{
		return false;
	}

	player.bet = value;
	return true;
}

bool placeBet(Player& player)
{
	// Refuse first, modify afterwards: a refused bet must change nothing.
	// The bet is checked too, because the field is public and can be written directly.
	if (!isAllowedBet(player.bet) || player.credits < player.bet)
	{
		return false;
	}

	player.credits -= player.bet;
	player.totalBet += player.bet;
	return true;
}

void collectGain(Player& player, int gain)
{
	if (gain < 0)
	{
		throw std::invalid_argument("collectGain: gain must not be negative");
	}

	player.credits += gain;
	player.spins++;

	if (gain > 0)
	{
		player.winningSpins++;
		player.totalWon += gain;

		if (gain > player.biggestGain)
		{
			player.biggestGain = gain;
		}
	}
}

bool isGameOver(const Player& player)
{
	// ALLOWED_BETS is sorted in ascending order: front() is the smallest bet
	return player.credits < ALLOWED_BETS.front();
}

void lowerBetIfNeeded(Player& player)
{
	// The bet is already affordable: never raise it
	if (player.bet <= player.credits)
	{
		return;
	}

	// Look for the highest affordable bet, starting from the biggest one
	for (size_t i = ALLOWED_BETS.size(); i > 0; i--)
	{
		if (ALLOWED_BETS[i - 1] <= player.credits)
		{
			player.bet = ALLOWED_BETS[i - 1];
			return;
		}
	}

	// Nothing is affordable: keep the bet valid anyway
	player.bet = ALLOWED_BETS.front();
}

void resetPlayer(Player& player)
{
	player = Player{};
}