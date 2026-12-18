// 03-three-reels.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <random>
#include <vector>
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

void showVector(const std::vector<Symbol>& reel)
{
    for (std::size_t i = 0; i < reel.size(); ++i)
    {
        std::cout << i << ": " << symbolToString(reel[i]) << '\n';
    }
}

void showPickedSymbols(const PickedSymbols& visible)
{
    std::cout << "  top    : " << symbolToString(visible.top) << "\n";
    std::cout << "  middle : " << symbolToString(visible.middle) << "\n";
    std::cout << "  bottom : " << symbolToString(visible.bottom) << "\n";
}

PickedSymbols getPickedSymbols(const std::vector<Symbol>& reel, int position)
{
    const int size = static_cast<int>(reel.size());

    const int above = (position + size - 1) % size;

    const int below = (position + 1) % size;
  
    return { reel[above], reel[position], reel[below] };
}

Symbol symbolAtRow(const PickedSymbols& p, int row)
{
    if (row == 0) return p.top;
    if (row == 1) return p.middle;
    return p.bottom;
}

void showGrid(const std::vector<PickedSymbols>& picked)
{
    for (int row = 0; row < 3; row++)
    {
        for (const auto& reel : picked)
        {
            std::cout << symbolToString(symbolAtRow(reel, row)) << "\t";
        }

        std::cout << "\n";
    }
}

const int REEL_COUNT = 3;
const int symbolNumber = 6;

void runSimulation(const std::vector<std::vector<Symbol>>& reels)
{
    const int drawCount = 500000;
    
    int threeOfAKindCount = 0;

    int twoCherries = 0;

    std::vector<int> symbolCount(symbolNumber, 0);

    int readErrors = 0;

    for (int i = 0; i < drawCount; i++)
    {
        std::vector<PickedSymbols> picked;

        for (const auto& reel : reels)
        {
            const int lastIndex = static_cast<int>(reel.size()) - 1;

            const int pos = generateNumber(generator(), 0, lastIndex);

            picked.push_back(getPickedSymbols(reel, pos));

            // Verification: expected values computed with a different method:: suggested by AI for the test
            const PickedSymbols& current = picked.back();
            const Symbol expectedTop = (pos == 0) ? reel[lastIndex] : reel[pos - 1];
            const Symbol expectedBottom = (pos == lastIndex) ? reel[0] : reel[pos + 1];

            if (current.top != expectedTop
                || current.middle != reel[pos]
                || current.bottom != expectedBottom)
            {
                readErrors++;
            }
        }
        
        if (picked[0].middle == picked[1].middle && picked[1].middle == picked[2].middle)
        {
            threeOfAKindCount++;

            symbolCount[static_cast<int>(picked[0].middle)]++;
        }

        int cherries = 0;

        for (int i = 0; i < REEL_COUNT; i++)
        {
            if (picked[i].middle == Symbol::CHERRY) 
            {
                cherries++;
            }
        }

        if (cherries == 2)
        {
            twoCherries++;
        }
        
        picked.clear();
    }
    std::cout << "\nErreurs de lecture: " << readErrors << "\n";
    double successRate = (static_cast<double>(threeOfAKindCount) / drawCount) * 100.0;
    double twoCherriesRate = (static_cast<double>(twoCherries) / drawCount) * 100.0;

    std::cout << "Nombre de tirages: " << drawCount << "\nNombres de tirages reussis: " << threeOfAKindCount 
        << "\nPourcentage de reussite: " << successRate << "%"
        << "\nNombre de tirages avec exactement 2 cerises : " << twoCherries 
        << "\nPourcentage d'obtention de 2 cerise: " << twoCherriesRate << "%" << "\n\n";

    for (int i = 0; i < symbolNumber; ++i)
    {
        double pourcentage = (static_cast<double>(symbolCount[i]) / drawCount) * 100.0;

        std::cout << symbolToString(static_cast<Symbol>(i))
            << " : " << symbolCount[i]
            << " fois (" << pourcentage << "%)\n";
    }

}


int main()
{
    std::vector<std::vector<Symbol>> reels;

    for (int i = 0; i < REEL_COUNT; i++)
    {
        reels.push_back(generateReel(generator()));
    }

    runSimulation(reels);
}