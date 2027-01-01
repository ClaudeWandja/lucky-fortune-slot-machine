#include "logic/SlotMachine.h"
#include <doctest/doctest.h>
#include <array>
#include <stdexcept>
#include <vector>
#include <set>

namespace
{
    struct SpinCase
    {
        const char* name;
        int credits;                          // starting balance
        int bet;                              // starting bet
        std::array<int, REEL_COUNT> positions;
        bool accepted;                        // expected
        int betPaid;                          // expected result.bet
        int gain;                             // expected result.gain
        int creditsAfter;                     // expected player.credits
        int betAfter;                         // expected player.bet
        int spinsAfter;                       // expected player.spins
    };

    Player makePlayer(int credits, int bet)
    {
        Player p;
        p.credits = credits;
        p.bet = bet;
        return p;
    }
}

// All expected values are written by hand from the rules of the game
// (fixed reel strip, payout table, option B for the bet), never computed with the code under test.
TEST_CASE("SlotMachine: plannedSpin on refused spins")
{
    const std::vector<SpinCase> cases = {
        //  name                       credits bet  positions   accepted paid gain after betAfter spins
        { "bet 5 is not allowed",        10,   5,{ 1, 2, 4 }, false,   0,   0,   10,   5,     0 },
        { "balance below smallest bet",   9,  10,{ 1, 2, 4 }, false,   0,   0,    9,  10,     0 },
        { "balance too low for the bet", 60, 100,{ 1, 2, 4 }, false,   0,   0,   60, 100,     0 },
    };

    for (const auto& c : cases)
    {
        CAPTURE(c.name);

        Player p = makePlayer(c.credits, c.bet);
        const SpinResult result = plannedSpin(p, c.positions);

        CHECK_FALSE(result.accepted);
        CHECK(result.bet == c.betPaid);
        CHECK(result.gain == c.gain);
        CHECK(p.credits == c.creditsAfter);
        CHECK(p.bet == c.betAfter);
        CHECK(p.spins == c.spinsAfter);
        CHECK(p.totalBet == 0);
        CHECK(p.totalWon == 0);
    }
}

TEST_CASE("SlotMachine: plannedSpin on accepted spins")
{
    const std::vector<SpinCase> cases = {
        // ----- Losing spins ({1,2,4} = Lemon, Bell, Grape) -----
        // The balance reaches 0: no bet is affordable, so the bet goes back to the smallest one
        { "lose, balance falls to 0",       100, 100,{ 1, 2, 4 },    true, 100,    0,    0,  10, 1 },
        { "lose, bet lowered to 50",        150, 100,{ 1, 2, 4 },    true, 100,    0,   50,  50, 1 },
        { "lose, bet 10",                  1000,  10,{ 1, 2, 4 },    true,  10,    0,  990,  10, 1 },
        { "lose, wrap-around positions",   1000,  10,{ 19, 0, 5 },   true,  10,    0,  990,  10, 1 },

        // ----- Three of a kind, bet 10 -----
        { "3 Cherry",                      1000,  10,{ 0, 3, 6 },    true,  10,   80, 1070,  10, 1 },
        { "3 Lemon",                       1000,  10,{ 1, 5, 10 },   true,  10,  100, 1090,  10, 1 },
        { "3 Bell",                        1000,  10,{ 2, 7, 13 },   true,  10,  200, 1190,  10, 1 },
        { "3 Grape",                       1000,  10,{ 4, 11, 17 },  true,  10,  500, 1490,  10, 1 },
        { "3 Diamond",                     1000,  10,{ 8, 8, 8 },    true,  10, 1000, 1990,  10, 1 },
        { "3 Seven",                       1000,  10,{ 15, 15, 15 }, true,  10, 2500, 3490,  10, 1 },

        // ----- Exactly two cherries: the three placements -----
        { "Cherry Cherry Lemon",           1000,  10,{ 0, 3, 1 },    true,  10,   10, 1000,  10, 1 },
        { "Cherry Lemon Cherry",           1000,  10,{ 0, 1, 3 },    true,  10,   10, 1000,  10, 1 },
        { "Lemon Cherry Cherry",           1000,  10,{ 1, 0, 3 },    true,  10,   10, 1000,  10, 1 },

        // ----- Other bets -----
        { "3 Cherry, bet 100",             1000, 100,{ 0, 3, 6 },    true, 100,  800, 1700, 100, 1 },
        { "3 Seven, bet 100",               100, 100,{ 15, 15, 15 }, true, 100, 25000, 25000, 100, 1 },

        // ----- The balance touches 0 during the spin, then the gain brings it back -----
        { "pay the last credits, then win", 10,  10,{ 0, 3, 6 },    true,  10,   80,   80,  10, 1 },
    };

    for (const auto& c : cases)
    {
        CAPTURE(c.name);

        Player p = makePlayer(c.credits, c.bet);
        const SpinResult result = plannedSpin(p, c.positions);

        CHECK(result.accepted);
        CHECK(result.bet == c.betPaid);
        CHECK(result.gain == c.gain);
        CHECK(result.positions == c.positions);
        CHECK(p.credits == c.creditsAfter);
        CHECK(p.bet == c.betAfter);
        CHECK(p.spins == c.spinsAfter);
        CHECK(p.totalBet == c.betPaid);
        CHECK(p.totalWon == c.gain);
    }
}

TEST_CASE("SlotMachine: plannedSpin reads the grid around each position")
{
    // Reel strip around the tested positions: 18 Lemon, 19 Bell, 0 Cherry, 1 Lemon
    Player up = makePlayer(1000, 10);
    const SpinResult atStart = plannedSpin(up, { 0, 0, 0 });

    for (int i = 0; i < REEL_COUNT; i++)
    {
        CAPTURE(i);
        CHECK(symbolToString(atStart.grid[i].top) == "Bell");      // position 19 (wrap-around)
        CHECK(symbolToString(atStart.grid[i].middle) == "Cherry"); // position 0
        CHECK(symbolToString(atStart.grid[i].bottom) == "Lemon");  // position 1
    }

    Player down = makePlayer(1000, 10);
    const SpinResult atEnd = plannedSpin(down, { 19, 19, 19 });

    for (int i = 0; i < REEL_COUNT; i++)
    {
        CAPTURE(i);
        CHECK(symbolToString(atEnd.grid[i].top) == "Lemon");       // position 18
        CHECK(symbolToString(atEnd.grid[i].middle) == "Bell");     // position 19
        CHECK(symbolToString(atEnd.grid[i].bottom) == "Cherry");   // position 0 (wrap-around)
    }
}

TEST_CASE("SlotMachine: an invalid position costs nothing")
{
    const std::vector<std::array<int, REEL_COUNT>> badPositions = {
        { 0, 0, 20 },{ -1, 0, 0 },{ 0, 20, 0 },{ 100, 0, 0 },
    };

    for (const auto& positions : badPositions)
    {
        CAPTURE(positions[0]);
        CAPTURE(positions[1]);
        CAPTURE(positions[2]);

        Player p = makePlayer(1000, 100);

        CHECK_THROWS_AS(plannedSpin(p, positions), std::out_of_range);

        // The positions are checked BEFORE the bet is paid
        CHECK(p.credits == 1000);
        CHECK(p.bet == 100);
        CHECK(p.totalBet == 0);
        CHECK(p.spins == 0);
    }
}

TEST_CASE("SlotMachine: the same seed gives the same spins")
{
	SlotMachine first(42);
	SlotMachine second(42);
	Player a = makePlayer(100000, 10);
	Player b = makePlayer(100000, 10);

	for (int i = 0; i < 100; i++)
	{
		CAPTURE(i);

		const SpinResult resultA = first.spin(a);
		const SpinResult resultB = second.spin(b);

		CHECK(resultA.accepted == resultB.accepted);
		CHECK(resultA.positions == resultB.positions);
		CHECK(resultA.gain == resultB.gain);
		CHECK(a.credits == b.credits);
	}
}

TEST_CASE("SlotMachine: different seeds give different spins")
{
	SlotMachine first(1);
	SlotMachine second(2);
	Player a = makePlayer(100000, 10);
	Player b = makePlayer(100000, 10);

	int differentSpins = 0;

	for (int i = 0; i < 100; i++)
	{
		const SpinResult resultA = first.spin(a);
		const SpinResult resultB = second.spin(b);

		if (resultA.positions != resultB.positions)
		{
			differentSpins++;
		}
	}

	CHECK(differentSpins > 0);
}

TEST_CASE("SlotMachine: drawn positions are valid and evenly spread")
{
	SlotMachine machine(7);
	Player p = makePlayer(10000000, 10);

	std::array<std::array<int, REEL_LENGTH>, REEL_COUNT> seen = {};
	bool allValid = true;

	for (int i = 0; i < 100000; i++)
	{
		const SpinResult result = machine.spin(p);

		for (int reel = 0; reel < REEL_COUNT; reel++)
		{
			const int position = result.positions[reel];

			if (position < 0 || position >= REEL_LENGTH)
			{
				allValid = false;
			}
			else
			{
				seen[reel][position]++;
			}
		}
	}

	CHECK(allValid);

	// 100000 draws over 20 positions: about 5000 each
	for (int reel = 0; reel < REEL_COUNT; reel++)
	{
		for (int position = 0; position < REEL_LENGTH; position++)
		{
			CAPTURE(reel);
			CAPTURE(position);
			CHECK(seen[reel][position] > 4000);
			CHECK(seen[reel][position] < 6000);
		}
	}
}

TEST_CASE("SlotMachine: the reels do not stay frozen")
{
	SlotMachine machine(42);
	Player p = makePlayer(100000, 10);

	std::array<std::set<int>, REEL_COUNT> positionsSeen;
	int spinsWhereReelsDiffer = 0;

	for (int i = 0; i < 100; i++)
	{
		const SpinResult result = machine.spin(p);

		for (int reel = 0; reel < REEL_COUNT; reel++)
		{
			positionsSeen[reel].insert(result.positions[reel]);
		}

		if (result.positions[0] != result.positions[1])
		{
			spinsWhereReelsDiffer++;
		}
	}

	for (int reel = 0; reel < REEL_COUNT; reel++)
	{
		CAPTURE(reel);
		CHECK(positionsSeen[reel].size() > 1u);
	}

	CHECK(spinsWhereReelsDiffer > 0);
}

TEST_CASE("SlotMachine: a refused spin still draws its positions")
{
	// "reference" plays two accepted spins. "other" first plays a refused spin, then an accepted one.
	// If the refused spin consumed its three draws, the second spin of both machines is the same.
	SlotMachine reference(42);
	SlotMachine other(42);
	Player richForReference = makePlayer(100000, 10);
	Player rich = makePlayer(100000, 10);
	Player broke = makePlayer(5, 10);

	reference.spin(richForReference);
	const SpinResult expected = reference.spin(richForReference);

	const SpinResult refused = other.spin(broke);
	const SpinResult actual = other.spin(rich);

	CHECK_FALSE(refused.accepted);
	CHECK(broke.credits == 5);
	CHECK(broke.spins == 0);
	CHECK(actual.positions == expected.positions);
}

TEST_CASE("SlotMachine: every spin is consistent")
{
	SlotMachine machine(99);
	Player p = makePlayer(100000, 10);

	bool gridMatchesPositions = true;
	bool accountingIsRight = true;
	bool gainMatchesGrid = true;

	for (int i = 0; i < 1000; i++)
	{
		// All four bets get used
		setBet(p, ALLOWED_BETS[static_cast<std::size_t>(i) % ALLOWED_BETS.size()]);

		const int creditsBefore = p.credits;
		const SpinResult result = machine.spin(p);

		for (int reel = 0; reel < REEL_COUNT; reel++)
		{
			if (result.grid[reel].middle != getReel()[result.positions[reel]])
			{
				gridMatchesPositions = false;
			}
		}

		// balance after = balance before - bet paid + gain
		if (creditsBefore - result.bet + result.gain != p.credits)
		{
			accountingIsRight = false;
		}

		if (result.gain != getPayout(getMiddleRow(result.grid), result.bet))
		{
			gainMatchesGrid = false;
		}
	}

	CHECK(gridMatchesPositions);
	CHECK(accountingIsRight);
	CHECK(gainMatchesGrid);
}

TEST_CASE("SlotMachine: return rate of a long simulation")
{
	const int spinCount = 200000;

	SlotMachine machine(2027);
	Player p;

	long long totalBet = 0;
	long long totalWon = 0;

	for (int i = 0; i < spinCount; i++)
	{
		const SpinResult result = machine.spin(p);

		if (result.accepted)
		{
			totalBet += result.bet;
			totalWon += result.gain;
		}

		// Start a new game when the current one is over
		if (isGameOver(p))
		{
			resetPlayer(p);
		}
	}

	const double returnRate = 100.0 * static_cast<double>(totalWon) / static_cast<double>(totalBet);

	CAPTURE(returnRate);

	CHECK(totalBet == 10LL * spinCount);   // no spin was refused
	CHECK(returnRate > 90.0);
	CHECK(returnRate < 97.0);
}