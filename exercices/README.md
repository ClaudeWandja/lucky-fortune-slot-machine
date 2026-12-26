# Exercises

Small standalone console programs used to prototype and validate every
rule of Lucky Fortune before writing the real logic library. Each folder
is a Visual Studio solution and can be built on its own.

These exercises are kept as a record of the learning path. The code that
is used by the game lives in the `logic/` folder.

| Exercise | Topic | What it validates |
|---|---|---|
| `01-random-symbols` | Random symbol draw | One random generator created once, even distribution |
| `02-weighted-reel` | Weighted 20-position strip | Observed frequencies within +/- 1 point of the expected ones |
| `03-three-reels` | Three reels and neighbours | Top / middle / bottom symbols with wrap-around, 0 read errors |
| `04-payout` | Payout calculation | 22 test cases, return rate converges to about 93% |
| `05-player` | Player balance and bets | Allowed bets, refusals that change nothing, game over, automatic bet lowering |
| `06-spin` | Complete spin with fixed and random positions | Reels + payout + player assembled, deterministic test table |

## Build and run an exercise

1. Open the `.slnx` file of the exercise in Visual Studio
2. Select **x64** and **Debug**
3. Run with **Ctrl+F5**