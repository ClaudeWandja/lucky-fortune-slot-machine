// 06-spin.cpp : This file simulates a machine cycle from start to finish.
//

#include <iostream>
#include <random>
#include <vector>
#include <array>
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

struct Player    
{
    int credits = 1000;
    int bet = 100;
    int spins = 0;
    int winningSpins = 0;
    int biggestGain = 0;
    long long totalBet = 0;
    long long totalWon = 0;
};

const int REEL_COUNT = 3;

struct SpinResult 
{
    bool accepted = false;
    int bet = 0;
    int gain = 0;
    std::array<int, REEL_COUNT> position{};
    std::vector<PickedSymbols> grid;
};

// just for some tests not include in the project
struct TestData
{
    int bet;
    int credits;
    std::array<int, REEL_COUNT> pos;
};

const int symbolNumber = 6;

const int REEL_LENGTH = 20;    // 

const PayoutMultipliers mutipliers;

const std::array<int, 4> ALLOWED_BETS = { 10, 20, 50, 100 }; // Always keep this array in ascending order


bool isAllowedBet(int value)
{
    for (int allowed : ALLOWED_BETS)
    {
        if (allowed == value)
        {
            return true;
        }
    }
    return false;
}

bool setBet(Player& player, int value)
{
    if (isAllowedBet(value) && player.credits >= value)
    {
        player.bet = value;

        return true;
    }
    return false;
}

bool placeBet(Player& player)
{
    if (player.credits < player.bet || !isAllowedBet(player.bet))
    {
        return false;
    }

    player.credits -= player.bet;

    player.totalBet += player.bet;

    return true;
}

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

std::array<int, REEL_COUNT> generatePositions(std::mt19937& gen)
{
    std::array<int, REEL_COUNT> positions;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        positions.at(i) = generateNumber(gen, 0, REEL_LENGTH - 1);
    }

    return positions;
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

Symbol symbolAtRow(const PickedSymbols& p, int row)
{
    if (row == 0) return p.top;
    if (row == 1) return p.middle;
    return p.bottom;
}

void showGrid(const std::vector<PickedSymbols>& picked)
{
    for (int row = 0; row < REEL_COUNT; row++)
    {
        for (const auto& reel : picked)
        {
            std::cout << symbolToString(symbolAtRow(reel, row)) << "\t";
        }

        std::cout << "\n";
    }
}

bool isThreeOfAKind(const std::vector<Symbol>& middleSymbols)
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

    return (cherries == 2);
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

void collectGain(Player& player, int gain)
{
    player.credits += gain;

    player.spins++;

    if (gain > 0)
    {
        player.winningSpins++;

        player.totalWon += gain;
    }
    if (gain > player.biggestGain)
    {
        player.biggestGain = gain;
    }
}

bool isGameOver(const Player& player)
{
    return player.credits < ALLOWED_BETS.front();
}

void lowerBetIfNeeded(Player& player)
{
    if (player.bet >= player.credits || player.credits >= ALLOWED_BETS.back())
    {
        for (size_t i = ALLOWED_BETS.size(); i > 0; i--)
        {
            if (ALLOWED_BETS[i - 1] <= player.credits)
            {
                player.bet = ALLOWED_BETS[i - 1];
                return;
            }
        }
    }

    player.bet = ALLOWED_BETS.front();
}

void resetPlayer(Player& player)
{
    player = {};
}

SpinResult plannedSpin(Player& player, std::vector<std::vector<Symbol>>& reels, const std::array<int, REEL_COUNT>& positions)
{
    SpinResult result;

    //player.credits = 1000;

    // the bet cannot be placed
    if (!placeBet(player))
    {
        result.accepted = false;

        return result;
    }

    //Construct the grid once per reel, using the corresponding position
    for (int i = 0; i < REEL_COUNT; i++)
    {
        result.grid.push_back(getPickedSymbols(reels[i], positions.at(i)));
    }

    std::vector<Symbol> middles = getMiddleSymbol(result.grid);

    int gain = getPayout(middles, player.bet);

    result.bet = player.bet;

    collectGain(player, gain);

    result.accepted = true;
    result.gain = gain;
    result.position = positions;

    lowerBetIfNeeded(player);

    return result;
}

SpinResult randomSpin(Player& player, std::vector<std::vector<Symbol>>& reels, const std::array<int, REEL_COUNT>& positions, std::mt19937& gen)
{

    for (int i = 0; i < REEL_COUNT; i++)
    {
        reels.push_back(generateReel(gen));
    }

    return plannedSpin(player, reels, positions);

}

void showPosition(const std::array<int, REEL_COUNT>& position) 
{
    std::cout << "{ " << position.at(0) << ", " << position.at(1) << ", "
              << position.at(2) << " } \n";
}

void testPlannedSpin(Player& player, std::vector<std::vector<Symbol>>& reels) 
{

    std::vector<Symbol> reel1 = 
    {
        Symbol::CHERRY,  // 0
        Symbol::LEMON,   // 1
        Symbol::BELL,    // 2
        Symbol::CHERRY,  // 3
        Symbol::GRAPE,   // 4
        Symbol::LEMON,   // 5
        Symbol::CHERRY,  // 6
        Symbol::BELL,    // 7
        Symbol::DIAMOND, // 8
        Symbol::CHERRY,  // 9 
        Symbol::LEMON,   // 10
        Symbol::GRAPE,   // 11
        Symbol::CHERRY,  // 12
        Symbol::BELL,    // 13
        Symbol::LEMON,   // 14
        Symbol::SEVEN,   // 15
        Symbol::CHERRY,  // 16
        Symbol::GRAPE,   // 17
        Symbol::LEMON,   // 18
        Symbol::BELL     // 19
    };

    for (int i = 0; i < REEL_COUNT; i++)
    {
        reels.push_back(reel1);
    }

    std::vector<std::array<int, REEL_COUNT>> positions =
    {
        { 0, 3, 6 },{ 1, 5, 10 },{ 2, 7, 13 },
        { 4, 11, 17 },{ 8, 8, 8 },{ 15, 15, 15 },
        { 0, 3, 1 },{ 1, 2, 4 },{ 19, 0, 5 },
        { 0, 0, 0 },{ 19, 19, 19 }
    };

    std::vector<TestData> testCases =
    {
        /*bet , credits, pos{}*/
        { 5, 10,{ 1,2,4 } },
        { player.bet, 9,{ 1,2,4 } },
        { 100, 60,{ 1,2,4 } },
        { 100, 100,{ 1,2,4 } },
        { 100, 150,{ 1,2,4 } },
    };

    for (const TestData& testCase : testCases)
    {
        player.bet = testCase.bet;
        player.credits = testCase.credits;
        std::array<int, REEL_COUNT> position = testCase.pos;

        std::cout << "\nPOUR LA POSITION ";

        showPosition(position);

        std::cout << "Ancien solde: " << player.credits;
        std::cout << "\nMise Voulue: " << player.bet;

        SpinResult result = plannedSpin(player, reels, position);
        lowerBetIfNeeded(player);

        std::cout << "\nMise effectuee: " << result.bet << "\nMise totale: " << player.totalBet
            << "\nNouveau solde: " << player.credits << "\nGain: " << result.gain
            << "\nNouvelle mise possible : " << player.bet;

        std::cout << "\nGrille: \n";

        showGrid(result.grid);

        if (isGameOver(player))
        {
            std::cout << "\nGAME OVER\n";
        }
        resetPlayer(player);
    }
}

void testRandomSpin(Player& player, std::vector<std::vector<Symbol>>& reels, std::mt19937& gen)
{
    int drawCount = 50;

    for (int i = 0; i < drawCount; i++)
    {
        std::array<int, REEL_COUNT> positions = generatePositions(gen);

        std::cout << "\nPOUR LA POSITION ";

        showPosition(positions);

        std::cout << "Ancien solde: " << player.credits;
        std::cout << "\nMise Voulue: " << player.bet;

        SpinResult result = randomSpin(player, reels, positions, gen);

        lowerBetIfNeeded(player);

        std::cout << "\nMise effectuee: " << result.bet << "\nMise totale: " << player.totalBet
            << "\nNouveau solde: " << player.credits << "\nGain: " << result.gain
            << "\nNouvelle mise possible : " << player.bet;

        std::cout << "\nGrille: \n";

        showGrid(result.grid);

        if (isGameOver(player))
        {
            std::cout << "\nGAME OVER\n";
        }

        //resetPlayer(player);
    }
}

int main()
{
   
    std::vector<std::vector<Symbol>> reels;

    Player player;

    std::mt19937& gen = generator();

    //std::cout << "          PLANNED SPIN \n";
    //
    //testPlannedSpin(player, reels);

    std::cout << "          RANDOM SPIN \n";

    testRandomSpin(player, reels, gen);
    
}
