// 02-weighted-reel.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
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

std::mt19937& generator() 
{

    static std::mt19937 gen(std::random_device{}());

    return gen;
}

int generateNumber(int min, int max)
{
    std::uniform_int_distribution<int> dist(min, max);

    return dist(generator());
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

    //std::cout << "          AVANT LE SHUFFLE\n";
    //
    //for (std::size_t i = 0; i < reel.size(); ++i) {
    //    std::cout << i << ": " << symbolToString(reel[i]) << '\n';
    //}

    //std::shuffle(reel.begin(), reel.end(), gen);

    //std::cout << "          APRES LE SHUFFLE\n";

    //for (std::size_t i = 0; i < reel.size(); ++i) {
    //    std::cout << i << ": " << symbolToString(reel[i]) << '\n';
    //}
    return reel;
}

void testTirage(const std::vector<Symbol>& reel)
{
    const int nbTirages = 100000;
    const int nbSymboles = static_cast<int>(Symbol::NONE); 
    const int maxReelIndex = static_cast<int>(reel.size()) - 1;

    // 1. Tableau de comptage initialisé à 0 pour chaque symbole
    std::vector<int> compteurs(nbSymboles, 0);

    // 2. Boucle de simulation sur le reel
    for (int i = 0; i < nbTirages; ++i) {
        int selectNumber = generateNumber(0, maxReelIndex);
        Symbol s = reel[selectNumber];
        compteurs[static_cast<int>(s)]++;
    }

    // 3. Affichage des résultats en pourcentage avec le nom du symbole
    for (int i = 0; i < nbSymboles; ++i) {
        double pourcentage = (static_cast<double>(compteurs[i]) / nbTirages) * 100.0;
        std::cout << symbolToString(static_cast<Symbol>(i))
            << " : " << compteurs[i]
            << " fois (" << pourcentage << "%)\n";
    }
}


int main()
{
    std::vector<Symbol> reel = generateReel(generator());

    testTirage(reel);

    //std::vector<Symbol> pickedSymbol;

    //const int reelSize = reel.size() - 1;

    //for (int i = 0; i < 3; i++) 
    //{
    //    int selectnumber = generateNumber(0, reelSize);
    //    
    //    std::cout << "\n" << selectnumber << "\n";

    //    Symbol s = reel[selectnumber];

    //    pickedSymbol.push_back(s);
    //}

    //for (std::size_t i = 0; i < pickedSymbol.size(); ++i) {

    //    std::cout << i << ": " << symbolToString(pickedSymbol[i]) << '\n';
    //}
}
