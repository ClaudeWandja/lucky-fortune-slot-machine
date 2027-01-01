#include "logic/SlotMachine.h"
#include<stdexcept>

SlotMachine::SlotMachine()
    :m_generator(std::random_device{}())
{
}

SlotMachine::SlotMachine(unsigned int seed)
    :m_generator(seed)
{
}
namespace
{
    int generateNumber(std::mt19937& gen, int minValue, int maxValue)
    {
        std::uniform_int_distribution<int> dist(minValue, maxValue);

        return dist(gen);
    }

    std::array<int, REEL_COUNT> generatePositions(std::mt19937& gen)
    {
        std::array<int, REEL_COUNT> positions {};

        for (int i = 0; i < REEL_COUNT; i++)
        {
            positions.at(i) = generateNumber(gen, 0, REEL_LENGTH - 1);
        }

        return positions;
    }
}

SpinResult SlotMachine::spin(Player& player)
{
    std::array<int, REEL_COUNT> positions = generatePositions(this->m_generator);

    return plannedSpin(player, positions);;
}

SpinResult plannedSpin(Player& player, const std::array<int, REEL_COUNT>& positions)
{
    SpinResult result;

    for (int pos : positions)
    {
        if (pos < 0 || pos >= REEL_LENGTH)
        {
            throw std::out_of_range("Invalid position");
        }
    }

    if (placeBet(player))
    {
        result.accepted = true;
    }
    else
    {
        result.accepted = false;

        return result;
    }

    Grid grid;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        grid[i] = getVisibleSymbols(getReel(), positions[i]);
    }

    MiddleRow middles = getMiddleRow(grid);

    int gain = getPayout(middles, player.bet);

    result.bet = player.bet;

    collectGain(player, gain);

    lowerBetIfNeeded(player);

    result.grid = grid;
    result.gain = gain;
    result.positions = positions;

    return result;
}
