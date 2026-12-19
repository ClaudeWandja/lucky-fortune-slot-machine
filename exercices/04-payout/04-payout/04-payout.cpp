// 04-payout.cpp : This file calculates and returns the winnings from a bet, based on the items drawn.
//

#include <iostream>
#include <vector>
#include <random>
#include <string>

enum class Symbol
{
    BELL,
    CHERRY,
    DIAMOND,
    GRAPE,
    LEMON,
    SEVEN,
    NONE,    //  Invalid symbol. Must stay the LAST value: it is used to count the symbols.
};

struct PickedSymbols
{
    Symbol top;
    Symbol middle;
    Symbol bottom;
};

struct PayoutMultipliers
{
    int cherry = 8;
    int lemon = 10;
    int bell = 20;
    int grape = 50;
    int diamond = 100;
    int seven = 250;
    int twoCherries = 1;
};

const int REEL_COUNT = 3;

const int symbolNumber = 6;

const PayoutMultipliers mutipliers;

const int MAX_BET = 100;

struct PayoutTestCase
{
    std::string name;
    std::vector<PickedSymbols> picked; 
    int bet;
    int expected;
}; // Suggested by AI for testing

PickedSymbols makeReel(Symbol middle, Symbol top = Symbol::LEMON, Symbol bottom = Symbol::BELL)
{
    return { top, middle, bottom };
} // Suggested by AI for testing

std::vector<PayoutTestCase> buildPayoutTests()
{
    const Symbol C = Symbol::CHERRY;
    const Symbol L = Symbol::LEMON;
    const Symbol B = Symbol::BELL;
    const Symbol G = Symbol::GRAPE;
    const Symbol D = Symbol::DIAMOND;
    const Symbol S = Symbol::SEVEN;

    return {
        // ----- Three of a kind -----
        { "3 Cherry, bet 10",{ makeReel(C), makeReel(C), makeReel(C) },  10,     80 },
        { "3 Cherry, bet 100",{ makeReel(C), makeReel(C), makeReel(C) }, 100,    800 },
        { "3 Lemon, bet 20",{ makeReel(L), makeReel(L), makeReel(L) },  20,    200 },
        { "3 Bell, bet 50",{ makeReel(B), makeReel(B), makeReel(B) },  50,   1000 },
        { "3 Grape, bet 100",{ makeReel(G), makeReel(G), makeReel(G) }, 100,   5000 },
        { "3 Diamond, bet 10",{ makeReel(D), makeReel(D), makeReel(D) },  10,   1000 },
        { "3 Seven, bet 10",{ makeReel(S), makeReel(S), makeReel(S) },  10,   2500 },
        { "3 Seven, bet 100",{ makeReel(S), makeReel(S), makeReel(S) }, 100,  25000 },

        // ----- Exactly two cherries (the three possible placements) -----
        { "Cherry Cherry Lemon",{ makeReel(C), makeReel(C), makeReel(L) }, 100, 100 },
        { "Cherry Lemon Cherry",{ makeReel(C), makeReel(L), makeReel(C) },  50,  50 },
        { "Lemon Cherry Cherry",{ makeReel(L), makeReel(C), makeReel(C) },  20,  20 },
        { "Cherry Cherry Seven",{ makeReel(C), makeReel(C), makeReel(S) }, 100, 100 },
        { "Cherry Diamond Cherry",{ makeReel(C), makeReel(D), makeReel(C) },  10,  10 },

        // ----- No payout -----
        { "1 Cherry (1st reel)",{ makeReel(C), makeReel(L), makeReel(B) }, 100, 0 },
        { "1 Cherry (3rd reel)",{ makeReel(L), makeReel(B), makeReel(C) }, 100, 0 },
        { "2 Lemon",{ makeReel(L), makeReel(L), makeReel(B) }, 100, 0 },
        { "2 Seven",{ makeReel(S), makeReel(S), makeReel(C) }, 100, 0 },
        { "2 Diamond",{ makeReel(D), makeReel(D), makeReel(L) }, 100, 0 },
        { "All different",{ makeReel(L), makeReel(B), makeReel(G) }, 100, 0 },

        // ----- Only the middle row counts -----
        { "Cherries on top and bottom only",
          { makeReel(L, C, C), makeReel(B, C, C), makeReel(G, C, C) }, 100, 0 },
        { "3 Lemon, different top and bottom",
          { makeReel(L, C, C), makeReel(L, S, S), makeReel(L, D, D) },  20, 200 },
        { "2 Cherry in the middle, third reel surrounded by cherries",
          { makeReel(C), makeReel(C), makeReel(L, C, C) }, 100, 100 },
    };
}  // datasets provided by AI for testing

std::mt19937& generator()
{
    static std::mt19937 gen(std::random_device{}());

    return gen;
}

int generateNumber(std::mt19937& gen, int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);

    return dist(gen);
}

std::vector<Symbol> generateReel(std::mt19937& gen)
{
    std::vector<Symbol> reel;

    reel.reserve(20);

    reel.insert(reel.end(), 6, Symbol::CHERRY);
    reel.insert(reel.end(), 5, Symbol::LEMON);
    reel.insert(reel.end(), 4, Symbol::BELL);
    reel.insert(reel.end(), 3, Symbol::GRAPE);
    reel.insert(reel.end(), 1, Symbol::DIAMOND);
    reel.insert(reel.end(), 1, Symbol::SEVEN);

    std::shuffle(reel.begin(), reel.end(), gen);

    return reel;
}

std::string symbolToString(Symbol symbol)
{
    switch (symbol)
    {
    case Symbol::BELL:
        return "Bell";
    case Symbol::CHERRY:
        return "Cherry";
    case Symbol::DIAMOND:
        return "Diamond";
    case Symbol::GRAPE:
        return "Grape";
    case Symbol::LEMON:
        return "Lemon";
    case Symbol::SEVEN:
        return "Seven";
    default:
        return "Invalid symbol";
    }
}

PickedSymbols getPickedSymbols(const std::vector<Symbol>& reel, int position)
{
    const int size = static_cast<int>(reel.size());

    const int above = (position + size - 1) % size;

    const int below = (position + 1) % size;

    return { reel[above], reel[position], reel[below] };
}

std::vector<Symbol> getMiddleSymbol(const std::vector<PickedSymbols>& picked)
{
    std::vector<Symbol> middleSymbols(REEL_COUNT);

    for (int i = 0; i < REEL_COUNT; i++)
    {
        middleSymbols[i] = picked[i].middle;
    }

    return middleSymbols;
}

bool isThreeOfAKind (const std::vector<Symbol>& middleSymbols)
{ 
    return (middleSymbols[0] == middleSymbols[1] && middleSymbols[1] == middleSymbols[2]);
}

bool hasExactlyTwoCherries(const std::vector<Symbol>& middleSymbols)
{ 
    int cherries = 0;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        if (middleSymbols[i] == Symbol::CHERRY)
        {
            cherries++;
        }
    }

    return ( cherries == 2 );
}

int getPayout(const std::vector<Symbol>& middleSymbols, int bet)
{
    if (hasExactlyTwoCherries(middleSymbols))
    {
        return bet * mutipliers.twoCherries;
    }

    if (isThreeOfAKind(middleSymbols))
    {
        switch (middleSymbols[0])
        {
        case Symbol::CHERRY:
            return bet * mutipliers.cherry;
        case Symbol::LEMON:
            return bet * mutipliers.lemon;
        case Symbol::BELL:
            return bet * mutipliers.bell;
        case Symbol::GRAPE:
            return bet * mutipliers.grape;
        case Symbol::DIAMOND:
            return bet * mutipliers.diamond;
        case Symbol::SEVEN:
            return bet * mutipliers.seven;
        default:
            return 0;
        }
    }
    return 0;
}

int runPayoutTests()
{
    const std::vector<PayoutTestCase> tests = buildPayoutTests();
    int failures = 0;

    for (const auto& test : tests)
    {
        std::vector<Symbol> middle = getMiddleSymbol(test.picked);
        const int result = getPayout(middle, test.bet);

        if (result == test.expected)
        {
            std::cout << "OK     " << test.name << "\n";
        }
        else
        {
            std::cout << "ERROR  " << test.name
                << " (expected " << test.expected
                << ", got " << result << ")\n";
            failures++;
        }
    }

    std::cout << "\n" << (tests.size() - failures) << " / " << tests.size()
        << " tests passed\n";

    return failures;
}

void runSimulation(std::vector<std::vector<Symbol>>& reels)
{
    const int drawCount = 100000;

    int cumulatedGain = 0;

    int cumulatedBet = 0;

    std::mt19937& gen = generator();

    for (int i = 0; i < drawCount; i++)
    {
        std::vector<PickedSymbols> picked;

        for (const auto& reel : reels)
        {
            const int lastIndex = static_cast<int>(reel.size()) - 1;

            const int pos = generateNumber(gen, 0, lastIndex);

            picked.push_back(getPickedSymbols(reel, pos));
        }

        std::vector<Symbol> middleSymbols = getMiddleSymbol(picked);

        int bet = generateNumber(gen, 1, MAX_BET);

        cumulatedGain += getPayout(middleSymbols, bet);

        cumulatedBet += bet;
    }
    std::cout << "\nSTATISTIQUES DE LA SIMULATION A " << drawCount << " TIRAGES\n";

    double returnRate = (static_cast<double>(cumulatedGain) / cumulatedBet) * 100.0;

    std::cout << "Nombre de tirages: " << drawCount << "\nMises cumulees: " << cumulatedBet
        << "\nGains cumules: " << cumulatedGain 
        << "\nTaux de retour: " << returnRate << "%" << "\n\n";

}

int main()
{
    runPayoutTests();

    std::vector<std::vector<Symbol>> reels;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        reels.push_back(generateReel(generator()));
    }

    runSimulation(reels);
}
