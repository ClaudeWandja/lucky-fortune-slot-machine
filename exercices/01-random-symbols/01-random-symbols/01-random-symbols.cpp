// 01-random-symbols.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//

#include <iostream>
#include <random>

enum class Symbol
{
    BELL,
    CHERRY,
    DIAMOND, 
    GRAPE,
    LEMON,
    SEVEN,
    NONE,
};

int generateNumber( int min, int max)
{
    std::random_device rd;

    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(min, max);

    return dist(gen);
}

Symbol selectSymbol(int v) 
{
    switch (v)
    {
        case 0:
            return Symbol::BELL;
        case 1:
            return Symbol::CHERRY;
        case 2:
            return Symbol::DIAMOND;
        case 3:
            return Symbol::GRAPE;
        case 4: 
            return Symbol::LEMON;
        case 5: 
            return Symbol::SEVEN;
        default:
            return Symbol::NONE;
    }
}

void displaySymbolName(Symbol s) {
    
    std::string symbolName = "";

    switch (s)
    {
        case Symbol::BELL:
            symbolName = "Bell";
            break;
        case Symbol::CHERRY:
            symbolName = "Cherry";
            break;
        case Symbol::DIAMOND:
            symbolName = "Diamond";
            break;
        case Symbol::GRAPE:
            symbolName = "Grape";
            break;
        case Symbol::LEMON:
            symbolName = "Lemon";
            break;
        case Symbol::SEVEN:
            symbolName = "Seven";
            break;
        default:
            symbolName = "Invalid symbol";
            break;
    }

    std::cout << symbolName << "\n";
}

void testTirage() {
    
    const int nbSymboles = static_cast<int>(Symbol::NONE);

    const int nbTirages = 10000;

    // 1. Tableau de comptage initialisé à 0 pour chaque symbole
    std::vector<int> compteurs(nbSymboles, 0);

    // 2. Boucle de simulation sans affichage à chaque tour
    for (int i = 0; i < nbTirages; ++i) {
        int index = generateNumber(0, nbSymboles - 1);
        compteurs[index]++;
    }

    // 3. Affichage des résultats en pourcentage
    for (int i = 0; i < nbSymboles; ++i) {
        double pourcentage = (static_cast<double>(compteurs[i]) / nbTirages) * 100.0;
        std::cout << "Symbole " << i << " : " << compteurs[i]
            << " fois (" << pourcentage << "%)\n";
    }
}

int main()
{
    const int max = static_cast<int>(Symbol::NONE) - 1;

    for (int i = 0; i < 9; i++)
    {
        int seed = generateNumber(0, max);

        Symbol symbol = selectSymbol(seed);

        displaySymbolName(symbol);
    }
    
}
