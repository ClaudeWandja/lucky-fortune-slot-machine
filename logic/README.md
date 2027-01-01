# Logic library

The rules of Lucky Fortune, written as a static library with no graphics.
It does not depend on SFML and never prints to the console, so every rule
can be unit-tested without opening a window.

## Rules of the library

- No SFML, no `std::cout` and no file path to an image or a sound
- The result of a spin is decided here, before any animation starts
- A refused action never modifies anything
- Every rule has a unit test in `tests/`

## Modules

| Module | Responsibility | Prototyped in | Status |
|---|---|---|---|
| `Symbol` | The six symbols and their names | exercise 01 | Done |
| `Reel` | Fixed 20-position strip, visible symbols with wrap-around | exercises 02 and 03 | Done |
| `PayoutCalculator` | Payout multipliers and combination detection | exercise 04 | done |
| `Player` | Balance, allowed bets, statistics, game over | exercise 05 | done |
| `PayoutCalculator` | Payout multipliers and combination detection | exercise 04 | Done |
| `Player` | Balance, allowed bets, statistics, game over | exercise 05 | planned |
| `SlotMachine` | One complete spin, random or with fixed positions | exercise 06 | planned |

## Game rules reference

| Middle row | Payout (x bet) |
|---|---|
| 3 Cherry | x8 |
| 3 Lemon | x10 |
| 3 Bell | x20 |
| 3 Grape | x50 |
| 3 Diamond | x100 |
| 3 Seven | x250 |
| Exactly 2 Cherry | x1 |
| Anything else | 0 |

Allowed bets: 10, 20, 50, 100. Starting balance: 1,000 credits.
The game is over when the balance is below the smallest allowed bet.
Expected return rate: about 93%.

## Design decisions

- **Deterministic core.** A spin with chosen positions contains no randomness, so it can be tested with exact expected values. The random spin only draws three positions and delegates to it.
- **One generator, passed by reference.** A copied generator would repeat the same numbers on every spin.
- **Bets stay valid.** After a spin, the player's bet is always one of the allowed values, even when the balance is too low to pay it.
- **Integers for credits.** Totals use `long long` so long simulations cannot overflow.

## Build and test

1. Open the repository root folder in Visual Studio (File, Open, Folder)
2. Select `x64-Debug` and the startup item `lucky-logic-tests.exe`
3. Run with Ctrl+F5

Includes are written from the repository root, for example `#include "logic/Symbol.h"`.