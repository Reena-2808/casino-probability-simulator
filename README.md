# C++ Casino Probability Simulator

A modular **C++17 Monte Carlo simulation engine** for analyzing casino games. It compares empirical results from millions of simulated trials against exact analytical formulas for **Expected Value (EV)**, **Variance**, **Standard Deviation**, **Return-to-Player (RTP)**, and **House Edge**.

---

## Features

- **Modern C++ RNG:** Uses 64-bit Mersenne Twister (`std::mt19937_64`) seeded via `std::random_device`, paired with `std::uniform_int_distribution` and `std::discrete_distribution`.
- **Numerically Stable Statistics:** Implements **Welford's online algorithm** to compute running mean and variance without floating-point overflow or catastrophic cancellation across millions of trials.
- **Theoretical vs. Empirical Validation:** Automatically computes exact closed-form EV, variance, RTP, and house edge alongside simulated metrics.
- **95% Confidence Interval for RTP:** Estimates sampling error using the Central Limit Theorem ($\text{MOE} = 1.96 \times \frac{\sigma}{\sqrt{N}} / \text{bet}$).
- **ASCII Payout Histogram:** Visualizes the empirical discrete probability distribution of payouts in the terminal.

---

## Included Games

| Game | Distribution Type | Theoretical RTP | Variance Profile |
| :--- | :--- | :---: | :--- |
| **European Roulette (Red/Black)** | Uniform (18/37 win) | 97.297% | Low |
| **European Roulette (Straight-Up)** | Uniform (1/37 win) | 97.297% | High (34x Red/Black) |
| **Craps (Pass Line)** | Multi-stage Conditional (244/495 win) | 98.586% | Low |
| **3-Reel Weighted Slot Machine** | Weighted Discrete (`std::discrete_distribution`) | 96.750% | Very High (Jackpot-driven) |

---

## Project Structure

```text
casino-simulator/
├── StatsEngine.h   # Online EV, variance, std dev, RTP, 95% CI, and ASCII histogram
├── Game.h          # Abstract CasinoGame interface & TheoreticalMetrics struct
├── Games.h         # Roulette, Craps, and Weighted Slot Machine implementations
├── main.cpp        # Monte Carlo runner, comparative benchmark, and CLI menu
├── .gitignore      # Ignores compiled binaries and IDE files
└── README.md       # Project documentation
```

---

## Build & Run

Compile with `-O3` optimization for fast execution across millions of trials:

### GCC (`g++`)
```bash
g++ -std=c++17 -O3 -Wall -Wextra main.cpp -o casino_sim
./casino_sim
```

### Clang (`clang++`)
```bash
clang++ -std=c++17 -O3 -Wall -Wextra main.cpp -o casino_sim
./casino_sim
```

### MSVC (Windows Developer Command Prompt)
```cmd
cl /std:c++17 /O2 /EHsc main.cpp /Fe:casino_sim.exe
casino_sim.exe
```

---

## Sample Output

Running **3-Reel Weighted Slot Machine** for 1,000,000 trials at $10 per spin:

```text
==================================================================
  GAME: 3-Reel Weighted Slot Machine
  Weighted discrete distribution with tiered jackpot payouts.
  Trials: 1000000 | Bet: $10.00 | Time: 41
