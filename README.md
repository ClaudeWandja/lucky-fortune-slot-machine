# Lucky Fortune

A 2D slot machine game in C++17 with SFML 3, built step by step as a
video game programming portfolio project.

> **Status: work in progress.** The game logic is being prototyped through
> small console exercises. The graphical game (SFML) comes next.
> Credits are virtual only: no real money is involved.

## The game

- 3 reels, 3 visible rows, one winning line (the middle row)
- 6 symbols: Cherry, Lemon, Bell, Grape, Diamond, Seven
- Each reel is a looping strip of 20 positions (Cherry x6, Lemon x5, Bell x4, Grape x3, Diamond x1, Seven x1)
- Starting balance of 1,000 credits, bets of 10 / 20 / 50 / 100 (planned)

### Payouts (multiplier of the bet)

| Middle row | Payout |
|---|---|
| 3 Cherry | x8 |
| 3 Lemon | x10 |
| 3 Bell | x20 |
| 3 Grape | x50 |
| 3 Diamond | x100 |
| 3 Seven | x250 |
| Exactly 2 Cherry (any position) | x1 |
| Anything else | 0 |

Theoretical return rate: about 93.4%. About 24% of the spins pay something.

## Current state: exercises

Each exercise is a small standalone console program in `exercices/`.
The goal is to validate every rule of the game before building the real
logic library and the graphical interface.

| Exercise | Topic | What it validates |
|---|---|---|
| `01-random-symbols` | Random symbol draw | One random generator created once, even distribution |
| `02-weighted-reel` | Weighted 20-position strip | Observed frequencies within +/- 1 point of the expected ones |
| `03-three-reels` | Three reels and neighbours | Top / middle / bottom symbols with wrap-around, 0 read errors |
| `04-payout` | Payout calculation | 22 test cases, return rate converges to about 93% |
| `05-player` | Player balance and bets | Allowed bets, refusals that change nothing, game over, automatic bet lowering |
| `06-spin` | Complete spin with fixed positions | Reels + payout + player assembled, deterministic test table |

### Simulation results (exercise 04)

| Spins | Return rate |
|---|---|
| 100,000 | 90.72% |
| 500,000 | 94.52% |
| 1,000,000 | 92.74% |
| 10,000,000 | 93.56% |

## Tech stack

- C++17, standard library only for now
- Visual Studio (recent version, the `.slnx` solution format is used), Windows x64
- Planned: SFML 3.0.2 and CMake

## Build and run an exercise

1. Clone the repository
2. Open the `.slnx` file of an exercise (for example `exercices/04-payout/04-payout.slnx`) in Visual Studio
3. Select the **x64** platform and the **Release** configuration (much faster for simulations)
4. Run with **Ctrl+F5**

## Repository structure

```
lucky-fortune-slot-machine/
├─ exercices/                 (Unchanged)
├─ logic/
│  ├─ CMakeLists.txt
│  ├─ README.md
│  ├─ Symbol.h / Symbol.cpp
│  ├─ Reel.h / Reel.cpp
│  ├─ PayoutCalculator.h / PayoutCalculator.cpp
│  ├─ Player.h / Player.cpp
│  └─ SlotMachine.h / SlotMachine.cpp
├─ tests/
│  ├─ CMakeLists.txt
│  └─ logic_tests.cpp
├─ CMakeLists.txt             (new one, to the root)
└─ ...
```

## Roadmap

- [x] Exercise 01: random symbols
- [x] Exercise 02: weighted reel strip
- [x] Exercise 03: three reels
- [x] Exercise 04: payout calculation and return rate simulation
- [x] Exercise 05: player (balance, bet selection)
- [x] Exercise 06: complete spin
- [ ] Game logic library with unit tests
- [ ] SFML: window, scenes, buttons, reel animation, sounds
- [ ] Menu, rules and payouts screen, settings, statistics, save and load
- [ ] Screenshots and first release

## Credits and license

Code by Claude. See [LICENSE](LICENSE).
Graphic and sound credits will be listed here once assets are added.