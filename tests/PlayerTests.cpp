#include <doctest/doctest.h>
#include <vector>
#include <stdexcept>
#include "logic/Player.h"

namespace
{
	struct LowerBetCase
	{
		int credits;
		int betBefore;
		int betAfter;
	};

	// Builds a player in a given situation
	Player makePlayer(int credits, int bet)
	{
		Player p;
		p.credits = credits;
		p.bet = bet;
		return p;
	}
}

TEST_CASE("Player: a new player starts correctly")
{
	Player p;

	CHECK(p.credits == 1000);
	CHECK(p.bet == 10);
	CHECK(p.spins == 0);
	CHECK(p.winningSpins == 0);
	CHECK(p.biggestGain == 0);
	CHECK(p.totalBet == 0);
	CHECK(p.totalWon == 0);
}

TEST_CASE("Player: allowed bets")
{
	for (int valid : { 10, 20, 50, 100 })
	{
		CAPTURE(valid);
		CHECK(isAllowedBet(valid));
	}

	for (int invalid : { 0, 15, 30, 101, 1000, -10 })
	{
		CAPTURE(invalid);
		CHECK_FALSE(isAllowedBet(invalid));
	}
}

TEST_CASE("Player: setBet")
{
	Player p;

	CHECK(setBet(p, 50));
	CHECK(p.bet == 50);

	// A refused bet leaves the current bet untouched
	CHECK_FALSE(setBet(p, 30));
	CHECK(p.bet == 50);

	CHECK_FALSE(setBet(p, 0));
	CHECK(p.bet == 50);

	CHECK_FALSE(setBet(p, -10));
	CHECK(p.bet == 50);

	Player rich = makePlayer(1000, 10);
	CHECK(setBet(rich, 100));
	CHECK(rich.bet == 100);

	// Boundary: the balance covers the bet exactly
	Player edge = makePlayer(100, 10);
	CHECK(setBet(edge, 100));
	CHECK(edge.bet == 100);

	// Boundary: one credit short
	Player poor = makePlayer(99, 10);
	CHECK_FALSE(setBet(poor, 100));
	CHECK(poor.bet == 10);

	Player poorer = makePlayer(60, 10);
	CHECK_FALSE(setBet(poorer, 100));
	CHECK(poorer.bet == 10);
}

TEST_CASE("Player: placeBet accepts and pays")
{
	Player a = makePlayer(1000, 100);
	CHECK(placeBet(a));
	CHECK(a.credits == 900);
	CHECK(a.totalBet == 100);
	CHECK(a.bet == 100);

	// The balance can drop to exactly 0
	Player b = makePlayer(100, 100);
	CHECK(placeBet(b));
	CHECK(b.credits == 0);

	// Two bets in a row add up
	Player e = makePlayer(1000, 100);
	CHECK(placeBet(e));
	CHECK(placeBet(e));
	CHECK(e.credits == 800);
	CHECK(e.totalBet == 200);
}

TEST_CASE("Player: placeBet refuses without changing anything")
{
	// Balance too low
	Player c = makePlayer(50, 100);
	CHECK_FALSE(placeBet(c));
	CHECK(c.credits == 50);
	CHECK(c.bet == 100);
	CHECK(c.totalBet == 0);
	CHECK(c.spins == 0);

	Player d = makePlayer(5, 10);
	CHECK_FALSE(placeBet(d));
	CHECK(d.credits == 5);
	CHECK(d.totalBet == 0);
	CHECK(d.spins == 0);

	// A bet written directly in the player, bypassing setBet
	for (int badBet : { 15, 0, -10 })
	{
		CAPTURE(badBet);

		Player p = makePlayer(1000, badBet);
		CHECK_FALSE(placeBet(p));
		CHECK(p.credits == 1000);
		CHECK(p.bet == badBet);
		CHECK(p.totalBet == 0);
		CHECK(p.spins == 0);
	}
}

TEST_CASE("Player: collectGain")
{
	// A winning spin
	Player a = makePlayer(900, 100);
	collectGain(a, 800);
	CHECK(a.credits == 1700);
	CHECK(a.spins == 1);
	CHECK(a.winningSpins == 1);
	CHECK(a.totalWon == 800);
	CHECK(a.biggestGain == 800);

	// A gain of 0: the spin is counted, but it is not a winning spin
	Player b = makePlayer(900, 100);
	collectGain(b, 0);
	CHECK(b.credits == 900);
	CHECK(b.spins == 1);
	CHECK(b.winningSpins == 0);
	CHECK(b.totalWon == 0);
	CHECK(b.biggestGain == 0);

	// The biggest gain never goes down
	Player c = makePlayer(500, 10);
	collectGain(c, 400);
	collectGain(c, 100);
	CHECK(c.biggestGain == 400);

	// ... and it goes up when a bigger gain comes
	Player d = makePlayer(500, 10);
	collectGain(d, 100);
	collectGain(d, 400);
	CHECK(d.biggestGain == 400);
}

TEST_CASE("Player: collectGain refuses a negative gain")
{
	Player p = makePlayer(500, 10);
	collectGain(p, 400);
	collectGain(p, 100);

	CHECK_THROWS_AS(collectGain(p, -10), std::invalid_argument);

	// Nothing was modified by the refused call
	CHECK(p.credits == 1000);
	CHECK(p.spins == 2);
	CHECK(p.winningSpins == 2);
	CHECK(p.totalWon == 500);
	CHECK(p.biggestGain == 400);
}

TEST_CASE("Player: isGameOver")
{
	CHECK_FALSE(isGameOver(makePlayer(1000, 10)));
	CHECK_FALSE(isGameOver(makePlayer(10, 10)));   // can still bet 10
	CHECK(isGameOver(makePlayer(9, 10)));
	CHECK(isGameOver(makePlayer(5, 10)));
	CHECK(isGameOver(makePlayer(0, 10)));
}

TEST_CASE("Player: lowerBetIfNeeded")
{
	const std::vector<LowerBetCase> cases = {
		{ 1000, 100, 100 },{ 100, 100, 100 },{ 99, 100, 50 },{ 60, 100, 50 },
		{ 49, 50, 20 },{ 19, 20, 10 },{ 10, 10, 10 },{ 5, 10, 10 },
		{ 60, 20, 20 },{ 1000, 10, 10 },
		// Nothing affordable: the bet goes back to the smallest allowed bet
		{ 9, 100, 10 },{ 0, 100, 10 },
	};

	for (const auto& c : cases)
	{
		CAPTURE(c.credits);
		CAPTURE(c.betBefore);

		Player p = makePlayer(c.credits, c.betBefore);
		lowerBetIfNeeded(p);

		CHECK(p.bet == c.betAfter);
	}
}

TEST_CASE("Player: resetPlayer")
{
	Player p;
	setBet(p, 100);
	placeBet(p);
	collectGain(p, 500);

	resetPlayer(p);

	CHECK(p.credits == 1000);
	CHECK(p.bet == 10);
	CHECK(p.spins == 0);
	CHECK(p.winningSpins == 0);
	CHECK(p.biggestGain == 0);
	CHECK(p.totalBet == 0);
	CHECK(p.totalWon == 0);
}

TEST_CASE("Player: statistics scenario")
{
	Player p;
	setBet(p, 100); placeBet(p); collectGain(p, 0);
	setBet(p, 50);  placeBet(p); collectGain(p, 400);
	setBet(p, 10);  placeBet(p); collectGain(p, 0);

	CHECK(p.credits == 1240);
	CHECK(p.spins == 3);
	CHECK(p.winningSpins == 1);
	CHECK(p.totalBet == 160);
	CHECK(p.totalWon == 400);
	CHECK(p.biggestGain == 400);
}

TEST_CASE("Player: losing streak")
{
	Player p;
	setBet(p, 100);

	bool neverNegative = true;
	bool neverRefused = true;
	int rounds = 0;

	while (!isGameOver(p) && rounds < 10000)
	{
		if (!placeBet(p)) { neverRefused = false; break; }
		collectGain(p, 0);
		lowerBetIfNeeded(p);

		if (p.credits < 0) { neverNegative = false; }
		rounds++;
	}

	CHECK(isGameOver(p));
	CHECK(rounds < 10000);   // the game ended by itself, not because of the safety limit
	CHECK(neverNegative);
	CHECK(neverRefused);
}