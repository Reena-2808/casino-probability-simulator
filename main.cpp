#include "Game.h"
#include "Games.h"
#include "StatsEngine.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <memory>
#include <random>
#include <vector>

void runSimulation(const CasinoGame &game, long long trials, double bet, std::mt19937_64 &rng, bool showHistogram = true)
{
    StatsEngine stats(bet);

    auto start = std::chrono::high_resolution_clock::now();
    for (long long i = 0; i < trials; ++i)
    {
        stats.recordTrial(game.play(bet, rng));
    }
    auto end = std::chrono::high_resolution_clock::now();
    double elapsedMs = std::chrono::duration<double, std::milli>(end - start).count();

    SimulationReport sim = stats.generateReport();
    TheoreticalMetrics theo = game.theoretical(bet);

    std::cout << "\n==================================================================\n";
    std::cout << "  GAME: " << game.name() << "\n";
    std::cout << "  " << game.description() << "\n";
    std::cout << "  Trials: " << trials << " | Bet: $" << std::fixed << std::setprecision(2) << bet
              << " | Time: " << std::setprecision(1) << elapsedMs << " ms\n";
    std::cout << "==================================================================\n";

    std::cout << std::left << std::setw(24) << "  Metric"
              << std::right << std::setw(18) << "Simulated"
              << std::setw(18) << "Theoretical" << "\n";
    std::cout << "  " << std::string(60, '-') << "\n";

    auto printRow = [](const std::string &label, double simVal, double theoVal, const std::string &suffix = "", int prec = 4)
    {
        std::cout << "  " << std::left << std::setw(22) << label
                  << std::right << std::fixed << std::setprecision(prec)
                  << std::setw(16) << simVal << suffix
                  << std::setw(16) << theoVal << suffix << "\n";
    };

    printRow("Expected Value ($)", sim.empiricalEV, theo.expectedValue, "", 4);
    printRow("Variance ($^2)", sim.empiricalVariance, theo.variance, "", 4);
    printRow("Std Deviation ($)", sim.empiricalStdDev, theo.stdDev, "", 4);
    printRow("RTP (%)", sim.empiricalRTP, theo.rtp, "%", 3);
    printRow("House Edge (%)", sim.houseEdge, theo.houseEdge, "%", 3);

    std::cout << "  " << std::string(60, '-') << "\n";
    std::cout << "  95% Confidence Interval for RTP : "
              << std::fixed << std::setprecision(3) << sim.empiricalRTP
              << "% +/- " << sim.rtpMarginOfError << "%\n";
    std::cout << "  Hit Frequency (Any Payout > $0) : "
              << std::setprecision(2) << sim.hitFrequency << "%\n";
    std::cout << "  Total Wagered / Returned        : $"
              << sim.totalWagered << " / $" << sim.totalReturned << "\n";

    if (showHistogram)
    {
        StatsEngine::printDistributionHistogram(sim);
    }
}

int main()
{
    // Seed 64-bit Mersenne Twister with hardware entropy
    std::random_device rd;
    std::mt19937_64 rng(rd());

    std::vector<std::unique_ptr<CasinoGame>> games;
    games.push_back(std::make_unique<RouletteRedBlack>());
    games.push_back(std::make_unique<RouletteStraightUp>());
    games.push_back(std::make_unique<CrapsPassLine>());
    games.push_back(std::make_unique<WeightedSlotMachine>());

    while (true)
    {
        std::cout << "\n=== C++ Casino Probability Simulator ===\n";
        for (size_t i = 0; i < games.size(); ++i)
        {
            std::cout << "  " << (i + 1) << ". " << games[i]->name() << "\n";
        }
        std::cout << "  " << (games.size() + 1) << ". Run All Games (Comparative Benchmark)\n";
        std::cout << "  0. Exit\n";
        std::cout << "Select an option: ";

        int choice = 0;
        if (!(std::cin >> choice) || choice == 0)
        {
            break;
        }

        if (choice < 1 || choice > static_cast<int>(games.size() + 1))
        {
            std::cout << "Invalid choice. Please try again.\n";
            continue;
        }

        long long trials = 1'000'000;
        double bet = 10.0;
        std::cout << "Enter number of Monte Carlo trials (e.g., 1000000): ";
        std::cin >> trials;
        std::cout << "Enter bet size per round ($): ";
        std::cin >> bet;

        if (trials <= 0 || bet <= 0.0)
        {
            std::cout << "Trials and bet size must be positive.\n";
            continue;
        }

        if (choice == static_cast<int>(games.size() + 1))
        {
            for (const auto &game : games)
            {
                runSimulation(*game, trials, bet, rng, true);
            }
        }
        else
        {
            runSimulation(*games[choice - 1], trials, bet, rng, true);
        }
    }

    return 0;
}