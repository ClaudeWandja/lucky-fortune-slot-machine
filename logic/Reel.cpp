#include "logic/Reel.h"
#include <stdexcept>

// PLACEHOLDER: deliberately wrong, so that the tests fail first.
const std::vector<Symbol>& getReel()
{
    static const std::vector<Symbol> reel =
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

    return reel;
}

VisibleSymbols getVisibleSymbols(const std::vector<Symbol>& reel, int position)
{
    if (position < 0 || position >= static_cast<int>(reel.size()))
    {
        throw std::out_of_range("getVisibleSymbols: position out of range");
    }

    const int size = static_cast<int>(reel.size());

    const int above = (position + size - 1) % size;

    const int below = (position + 1) % size;
    
    return { reel[above], reel[position], reel[below] };

}