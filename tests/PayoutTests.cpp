#include <doctest/doctest.h>
#include <vector>
#include <stdexcept>
#include "logic/PayoutCalculator.h"

struct PayoutCase
{
	const std::string name;
	MiddleRow row;
	int bet;
	int expected;
};

struct KindCase
{
	const std::string name;
	MiddleRow row;
	bool expected;
};

struct PayoutMultipliers
{
	int cherry = 8;
	int lemon = 10;
	int bell = 20;
	int grape = 50;
	int diamond = 100;
	int seven = 250;
	int null = 0;
};

const Symbol C = Symbol::CHERRY;
const Symbol L = Symbol::LEMON;
const Symbol B = Symbol::BELL;
const Symbol S = Symbol::SEVEN;
const Symbol D = Symbol::DIAMOND;
const Symbol G = Symbol::GRAPE;
const Symbol N = Symbol::NONE;


TEST_CASE("Payout: each combo returns the rigth multiplier")
{
	PayoutMultipliers p;

	CHECK(tripleMultiplier(B) == p.bell);
	CHECK(tripleMultiplier(C) == p.cherry);
	CHECK(tripleMultiplier(D) == p.diamond);
	CHECK(tripleMultiplier(G) == p.grape);
	CHECK(tripleMultiplier(L) == p.lemon);
	CHECK(tripleMultiplier(S) == p.seven);
	CHECK(tripleMultiplier(N) == p.null);
}

TEST_CASE("Payout: the middle row ignores top and bottom")
{
	const Grid grid = { {
		{ Symbol::CHERRY, Symbol::LEMON, Symbol::SEVEN },
		{ Symbol::SEVEN,  Symbol::BELL,  Symbol::CHERRY },
		{ Symbol::CHERRY, Symbol::GRAPE, Symbol::SEVEN },
	} };

	const MiddleRow row = getMiddleRow(grid);

	CHECK(symbolToString(row[0]) == "Lemon");
	CHECK(symbolToString(row[1]) == "Bell");
	CHECK(symbolToString(row[2]) == "Grape");

}

TEST_CASE("Payout: check if three of a kind")
{
	std::vector<KindCase> cases = {
		// ----- Three of a kind -----
		{ "3 Cherry ",{ C, C, C }, true },
		{ "3 Lemon ",{ L, L,L}, true },
		{ "3 Diamond ",{D, D, D }, true },
		{ "3 Seven ",{ S, S, S }, true },
		{ "3 Bell ",{ B, B, B }, true },
		{ "3 Grape ",{ G, G, G }, true },
		{ "3 NONE ",{ N, N, N }, true},

		// ----- Other combo -----
		{ "2 Cherry, lemon ",{ C, C, L }, false },
		{ "2 Bell, Grape ",{ B, B, G }, false },
		{ "2 Daimond, Seven ",{ D, D, S }, false },
		{ "lemon, grape, seven ",{ L, G, S }, false },
		{ "bell, cherry, diamond ",{ B, C, D }, false },
		{ "NONE, bell, NONE ",{ N, B, N }, false },
	};

	for (const auto& c : cases)
	{
		CAPTURE(c.name);
		CHECK(isThreeOfAKind(c.row) == c.expected);
	}
}

TEST_CASE("Payout: check if has exactly two cherries") 
{
	std::vector<KindCase> cases = {
		{ "Cherry Cherry Lemon",{ C, C, L }, true },
		{ "Cherry Lemon Cherry",{ C, L, C },  true },
		{ "Lemon Cherry Cherry",{ L, C, C },  true },
		{ "Cherry Cherry Seven",{ C, C, S }, true },
		{ "Cherry Diamond Cherry",{ C, D, C },  true },

		// ----- No payout -----
		{ "2 Lemon",{ L, L, C }, false},
		{ "2 Seven",{ S, S, C }, false },
		{ "2 Diamond",{ D, D, L }, false },
	};

	for (const auto& c : cases)
	{
		CAPTURE(c.name);
		CHECK(hasExactlyTwoCherries(c.row) == c.expected);
	}
}

TEST_CASE("Payout: payout table")
{

	const std::vector<PayoutCase> cases = {
		// ----- Three of a kind -----
		{ "3 Cherry, bet 10",{ C, C, C },  10,     80 },
		{ "3 Cherry, bet 100",{ C, C, C }, 100,    800 },
		{ "3 Lemon, bet 20",{ L, L, L },  20,    200 },
		{ "3 Bell, bet 50",{ B, B, B },  50,   1000 },
		{ "3 Grape, bet 100",{ G, G, G }, 100,   5000 },
		{ "3 Diamond, bet 10",{ D, D, D },  10,   1000 },
		{ "3 Seven, bet 10",{ S, S, S },  10,   2500 },
		{ "3 Seven, bet 100",{ S, S, S }, 100,  25000 },
		{ "3 None, bet 100",{ N, N, N }, 100,  0 },

		// ----- Exactly two cherries (the three possible placements) -----
		{ "Cherry Cherry Lemon",{ C, C, L }, 100, 100 },
		{ "Cherry Lemon Cherry",{ C, L, C },  50,  50 },
		{ "Lemon Cherry Cherry",{ L, C, C },  20,  20 },
		{ "Cherry Cherry Seven",{ C, C, S }, 100, 100 },
		{ "Cherry Diamond Cherry",{ C, D, C },  10,  10 },
		{ "Cherry None Cherry",{ C, N, C },  10,  0 },

		// ----- No payout -----
		{ "1 Cherry (1st reel)",{ C, L, B }, 100, 0 },
		{ "1 Cherry (3rd reel)",{ L, B, C }, 100, 0 },
		{ "2 Lemon",{ L, L, C }, 100, 0 },
		{ "2 Seven",{ S, S, C}, 100, 0 },
		{ "2 Diamond",{ D, D, L }, 100, 0 },
		{ "All different",{ L, B, G }, 100, 0 },
	};

	for (const auto& c : cases)
	{
		CAPTURE(c.name);
		CHECK(getPayout(c.row, c.bet) == c.expected);
	}
}

TEST_CASE("Payout: invalid bet is refused")
{
	const MiddleRow winningRow = { Symbol::CHERRY, Symbol::CHERRY, Symbol::CHERRY };
	const MiddleRow losingRow = { Symbol::LEMON, Symbol::BELL, Symbol::GRAPE };

	CHECK_THROWS_AS(getPayout(winningRow, 0), std::invalid_argument);
	CHECK_THROWS_AS(getPayout(winningRow, -1), std::invalid_argument);
	CHECK_THROWS_AS(getPayout(winningRow, -10), std::invalid_argument);

	// The bet is checked first, even when the row pays nothing
	CHECK_THROWS_AS(getPayout(losingRow, 0), std::invalid_argument);

	// The smallest valid bets are not refused
	CHECK_NOTHROW(getPayout(winningRow, 1));
	CHECK_NOTHROW(getPayout(winningRow, 10));
}

TEST_CASE("Payout: exact return rate over every combination of positions")
{
	const auto& reel = getReel();
	long long totalPayout = 0;
	int winningCombinations = 0;

	for (int a = 0; a < REEL_LENGTH; a++)
	{
		for (int b = 0; b < REEL_LENGTH; b++)
		{
			for (int c = 0; c < REEL_LENGTH; c++)
			{
				const MiddleRow row = { reel[a], reel[b], reel[c] };
				const int payout = getPayout(row, 1);

				totalPayout += payout;
				if (payout > 0) { winningCombinations++; }
			}
		}
	}

	CHECK(totalPayout == 7470);          // 7470 / 8000 = 93.375 %
	CHECK(winningCombinations == 1946);  // 434 three of a kind + 1512 two cherries
}