#include <doctest/doctest.h>
#include "logic/Reel.h"
#include <array>

const auto& reel = getReel();

TEST_CASE("Reel: the reel contains 20 items.")
{

	CHECK(reel.size() == REEL_LENGTH);
}

TEST_CASE("Reel: each symbol appears the right number of times") 
{

	// Same order as the Symbol enum: BELL, CHERRY, DIAMOND, GRAPE, LEMON, SEVEN, NONE
	const std::array<int, SYMBOL_COUNT + 1> expected = { 4, 6, 1, 3, 5, 1, 0 };

	std::array<int, SYMBOL_COUNT + 1> counts = {};

	for (Symbol s : reel)
	{
		counts[static_cast<int>(s)]++;
	}

	for (int j = 0; j <= SYMBOL_COUNT; j++)
	{
		CAPTURE(symbolToString(symbolFromIndex(j)));

		CHECK(counts[j] == expected[j]);
	}
}

TEST_CASE("Reel: no NONE in the reel")
{
	
	for (int i = 0; i < REEL_LENGTH; i++)
	{
		CAPTURE(i);

		CHECK(reel[i] != Symbol::NONE);
	}
}

TEST_CASE("Reel: two neighbouring positions never hold the same symbol")
{
	for (int i = 0; i < REEL_LENGTH; i++)
	{
		const int next = (i + 1) % REEL_LENGTH; // after position 19 comes position 0
		CAPTURE(i);
		CHECK(reel[i] != reel[next]);
	}
}

TEST_CASE("Reel: reading in the middle of the strip")
{
	const VisibleSymbols v = getVisibleSymbols(reel, 7);

	CHECK(symbolToString(v.top) == "Cherry");     // position 6
	CHECK(symbolToString(v.middle) == "Bell");    // position 7
	CHECK(symbolToString(v.bottom) == "Diamond"); // position 8
}

TEST_CASE("Reel: upward wrap-around")
{
	const VisibleSymbols v = getVisibleSymbols(reel, 0);

	CHECK(symbolToString(v.top) == "Bell");     // position 19
	CHECK(symbolToString(v.middle) == "Cherry");
	CHECK(symbolToString(v.bottom) == "Lemon"); // position 1
}

TEST_CASE("Reel: downward wrap-around")
{
	const VisibleSymbols v = getVisibleSymbols(reel, 19);

	CHECK(symbolToString(v.top) == "Lemon");     // position 18
	CHECK(symbolToString(v.middle) == "Bell");
	CHECK(symbolToString(v.bottom) == "Cherry"); // position 0
}

TEST_CASE("Reel: overall coherence for every position")
{
	for (int pos = 0; pos < REEL_LENGTH; pos++)
	{
		const Symbol expectedTop = (pos == 0) ? reel[REEL_LENGTH - 1] : reel[pos - 1];
		const Symbol expectedBottom = (pos == REEL_LENGTH - 1) ? reel[0] : reel[pos + 1];

		const VisibleSymbols v = getVisibleSymbols(reel, pos);

		CAPTURE(pos);
		CHECK(v.top == expectedTop);
		CHECK(v.middle == reel[pos]);
		CHECK(v.bottom == expectedBottom);
	}
}

TEST_CASE("Reel: invalid position")
{
	const auto& reel = getReel();

	CHECK_THROWS_AS(getVisibleSymbols(reel, -1), std::out_of_range);
	CHECK_THROWS_AS(getVisibleSymbols(reel, REEL_LENGTH), std::out_of_range);
	CHECK_THROWS_AS(getVisibleSymbols(reel, 100), std::out_of_range);

	CHECK_NOTHROW(getVisibleSymbols(reel, 0));
	CHECK_NOTHROW(getVisibleSymbols(reel, REEL_LENGTH - 1));
}