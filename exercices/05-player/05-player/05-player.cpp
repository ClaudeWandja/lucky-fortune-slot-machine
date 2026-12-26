// 05-player.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <string>
#include <array>
#include <vector>

struct Player
{
    int credits = 1000;
    int bet = 10;
    int spins = 0;
    int winningSpins = 0;
    int biggestGain = 0;
    long long totalBet = 0;
    long long totalWon = 0;
};

const std::array<int, 4> ALLOWED_BETS = { 10, 20, 50, 100 }; // Always keep this array in ascending order



bool isAllowedBet(int value);
bool setBet(Player& player, int value);
bool placeBet(Player& player);
void collectGain(Player& player, int gain);
bool isGameOver(const Player& player);
void lowerBetIfNeeded(Player& player);
void resetPlayer(Player& player);

// tests variables
int g_total = 0;
int g_failures = 0;

// THEORETICAL TEST FUNCTIONS PROPOSED BY AI
void check(const std::string& name, bool condition);
Player makePlayer(int credits, int bet);
void testIsAllowedBet();
void testSetBet();
void testPlaceBet();
void testCollectGain();
void testIsGameOver();
void testLowerBet();
void testResetPlayer();
void testStatsScenario();
void testLosingStreak();



int main()
{
    testIsAllowedBet();
    testSetBet();
    testPlaceBet();
    testCollectGain();
    testIsGameOver();
    testLowerBet();
    testResetPlayer();
    testStatsScenario();
    testLosingStreak();
}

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
    if (player.credits < player.bet)
    {
        return false;
    }

    player.credits -= player.bet;

    player.totalBet += player.bet;

    return true;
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
    if (player.bet > player.credits)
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
}

void resetPlayer(Player& player)
{
    player = {};
}

/////////  TESTSS FUNCTIONS DEFINITIONS

void check(const std::string& name, bool condition)
{
    g_total++;

    if (condition)
    {
        std::cout << "OK     " << name << "\n";
    }
    else
    {
        std::cout << "ERROR  " << name << "\n";
        g_failures++;
    }
}

// Builds a player in a given situation
Player makePlayer(int credits, int bet)
{
    Player p;
    p.credits = credits;
    p.bet = bet;
    return p;
}

void testIsAllowedBet()
{
    for (int valid : { 10, 20, 50, 100 })
    {
        check("allowed bet " + std::to_string(valid), isAllowedBet(valid));
    }
    for (int invalid : { 0, 15, 30, 101, 1000, -10 })
    {
        check("refused bet " + std::to_string(invalid), !isAllowedBet(invalid));
    }
}

void testSetBet()
{
    Player p;
    check("new player: bet is 10", p.bet == 10);
    check("set 50 accepted", setBet(p, 50) && p.bet == 50);
    check("set 30 refused, bet unchanged", !setBet(p, 30) && p.bet == 50);
    check("set 0 refused", !setBet(p, 0));
    check("set -10 refused", !setBet(p, -10));

    Player rich = makePlayer(1000, 10);
    check("1000 credits: set 100 accepted", setBet(rich, 100) && rich.bet == 100);

    Player edge = makePlayer(100, 10);
    check("100 credits: set 100 accepted (boundary)", setBet(edge, 100));

    Player poor = makePlayer(99, 10);
    check("99 credits: set 100 refused, bet unchanged", !setBet(poor, 100) && poor.bet == 10);

    Player poorer = makePlayer(60, 10);
    check("60 credits: set 100 refused", !setBet(poorer, 100));
}

void testPlaceBet()
{
    Player a = makePlayer(1000, 100);
    check("1000/100: accepted", placeBet(a));
    check("1000/100: credits 900", a.credits == 900);
    check("1000/100: totalBet 100", a.totalBet == 100);
    check("1000/100: bet unchanged", a.bet == 100);

    Player b = makePlayer(100, 100);
    check("100/100: accepted, credits 0", placeBet(b) && b.credits == 0);

    Player c = makePlayer(50, 100);
    check("50/100: refused", !placeBet(c));
    check("50/100: credits still 50", c.credits == 50);
    check("50/100: totalBet still 0", c.totalBet == 0);

    Player d = makePlayer(5, 10);
    check("5/10: refused, credits still 5", !placeBet(d) && d.credits == 5);

    Player e = makePlayer(1000, 100);
    placeBet(e);
    placeBet(e);
    check("two bets in a row: credits 800", e.credits == 800);
    check("two bets in a row: totalBet 200", e.totalBet == 200);
}

void testCollectGain()
{
    Player a = makePlayer(900, 100);
    collectGain(a, 800);
    check("gain 800: credits 1700", a.credits == 1700);
    check("gain 800: spins 1, winning spins 1", a.spins == 1 && a.winningSpins == 1);
    check("gain 800: totalWon and biggestGain 800", a.totalWon == 800 && a.biggestGain == 800);

    Player b = makePlayer(900, 100);
    collectGain(b, 0);
    check("gain 0: credits unchanged", b.credits == 900);
    check("gain 0: spin counted, not a winning spin", b.spins == 1 && b.winningSpins == 0);
    check("gain 0: totalWon and biggestGain still 0", b.totalWon == 0 && b.biggestGain == 0);

    Player c = makePlayer(500, 10);
    collectGain(c, 400);
    collectGain(c, 100);
    check("biggestGain never decreases", c.biggestGain == 400);
}

void testIsGameOver()
{
    check("1000 credits: not over", !isGameOver(makePlayer(1000, 10)));
    check("10 credits: not over (can still bet 10)", !isGameOver(makePlayer(10, 10)));
    check("9 credits: over", isGameOver(makePlayer(9, 10)));
    check("5 credits: over", isGameOver(makePlayer(5, 10)));
    check("0 credits: over", isGameOver(makePlayer(0, 10)));
}

struct LowerBetCase { int credits; int betBefore; int betAfter; };

void testLowerBet()
{
    const std::vector<LowerBetCase> cases = {
        { 1000, 100, 100 },{ 100, 100, 100 },{ 99, 100, 50 },{ 60, 100, 50 },
        { 49, 50, 20 },{ 19, 20, 10 },{ 10, 10, 10 },{ 5, 10, 10 },
        { 60, 20, 20 },{ 1000, 10, 10 },
    };

    for (const auto& c : cases)
    {
        Player p = makePlayer(c.credits, c.betBefore);
        lowerBetIfNeeded(p);
        check("lower bet: " + std::to_string(c.credits) + " credits, bet "
            + std::to_string(c.betBefore) + " -> " + std::to_string(c.betAfter),
            p.bet == c.betAfter);
    }
}

void testResetPlayer()
{
    Player p;
    setBet(p, 100);
    placeBet(p);
    collectGain(p, 500);

    resetPlayer(p);
    check("reset: credits 1000, bet 10", p.credits == 1000 && p.bet == 10);
    check("reset: spins, winning spins and biggest gain are 0",
        p.spins == 0 && p.winningSpins == 0 && p.biggestGain == 0);
    check("reset: totals are 0", p.totalBet == 0 && p.totalWon == 0);
}

void testStatsScenario()
{
    Player p;
    setBet(p, 100); placeBet(p); collectGain(p, 0);
    setBet(p, 50);  placeBet(p); collectGain(p, 400);
    setBet(p, 10);  placeBet(p); collectGain(p, 0);

    check("scenario: credits 1240", p.credits == 1240);
    check("scenario: 3 spins, 1 winning", p.spins == 3 && p.winningSpins == 1);
    check("scenario: totalBet 160, totalWon 400", p.totalBet == 160 && p.totalWon == 400);
    check("scenario: biggestGain 400", p.biggestGain == 400);
}

void testLosingStreak()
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

    check("losing streak: game ends", isGameOver(p));
    check("losing streak: credits never negative", neverNegative);
    check("losing streak: bet never refused while the game is on", neverRefused);
}