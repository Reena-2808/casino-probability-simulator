#pragma once

#include "Game.h"
#include <array>
#include <cmath>
#include <vector>

// 1. European Roulette: Red/Black (18/37 win, pays 2x bet)
class RouletteRedBlack : public CasinoGame
{
public:
    std::string name() const override { return "European Roulette (Red/Black)"; }
    std::string description() const override { return "37 pockets (0-36), 1:1 even-money bet, low variance."; }

    double play(double bet, std::mt19937_64 &rng) const override
    {
        std::uniform_int_distribution<int> wheel(0, 36);
        int pocket = wheel(rng);
        // Pockets 1..18 represent Red
        return (pocket >= 1 && pocket <= 18) ? (2.0 * bet) : 0.0;
    }

    TheoreticalMetrics theoretical(double bet) const override
    {
        constexpr double p = 18.0 / 37.0;
        double ex = p * (2.0 * bet);
        double ex2 = p * (4.0 * bet * bet);
        double var = ex2 - (ex * ex);
        double rtp = (ex / bet) * 100.0;
        return {ex - bet, var, std::sqrt(var), rtp, 100.0 - rtp};
    }
};

// 2. European Roulette: Straight-Up Single Number (1/37 win, pays 36x bet)
class RouletteStraightUp : public CasinoGame
{
public:
    std::string name() const override { return "European Roulette (Straight-Up)"; }
    std::string description() const override { return "Single number bet (35:1). Identical RTP to Red/Black, high variance."; }

    double play(double bet, std::mt19937_64 &rng) const override
    {
        std::uniform_int_distribution<int> wheel(0, 36);
        return (wheel(rng) == 17) ? (36.0 * bet) : 0.0;
    }

    TheoreticalMetrics theoretical(double bet) const override
    {
        constexpr double p = 1.0 / 37.0;
        double ex = p * (36.0 * bet);
        double ex2 = p * (36.0 * 36.0 * bet * bet);
        double var = ex2 - (ex * ex);
        double rtp = (ex / bet) * 100.0;
        return {ex - bet, var, std::sqrt(var), rtp, 100.0 - rtp};
    }
};

// 3. Craps: Pass Line Bet (Multi-stage conditional probability)
class CrapsPassLine : public CasinoGame
{
public:
    std::string name() const override { return "Craps (Pass Line)"; }
    std::string description() const override { return "Two 6-sided dice; come-out roll + point phase. High RTP (98.59%)."; }

    double play(double bet, std::mt19937_64 &rng) const override
    {
        std::uniform_int_distribution<int> die(1, 6);
        auto rollDice = [&]()
        { return die(rng) + die(rng); };

        int comeOut = rollDice();
        if (comeOut == 7 || comeOut == 11)
            return 2.0 * bet;
        if (comeOut == 2 || comeOut == 3 || comeOut == 12)
            return 0.0;

        int point = comeOut;
        while (true)
        {
            int nextRoll = rollDice();
            if (nextRoll == point)
                return 2.0 * bet;
            if (nextRoll == 7)
                return 0.0;
        }
    }

    TheoreticalMetrics theoretical(double bet) const override
    {
        // Exact analytical Pass Line win probability = 244 / 495
        constexpr double p = 244.0 / 495.0;
        double ex = p * (2.0 * bet);
        double ex2 = p * (4.0 * bet * bet);
        double var = ex2 - (ex * ex);
        double rtp = (ex / bet) * 100.0;
        return {ex - bet, var, std::sqrt(var), rtp, 100.0 - rtp};
    }
};

// 4. 3-Reel Weighted Slot Machine (Discrete Probability Distribution)
class WeightedSlotMachine : public CasinoGame
{
public:
    // Symbols: 0=Cherry, 1=Lemon, 2=Bell, 3=Bar, 4=Seven
    WeightedSlotMachine() : weights_{40.0, 30.0, 15.0, 10.0, 5.0} {}

    std::string name() const override { return "3-Reel Weighted Slot Machine"; }
    std::string description() const override { return "Weighted discrete distribution with tiered jackpot payouts."; }

    double play(double bet, std::mt19937_64 &rng) const override
    {
        std::discrete_distribution<int> reel(weights_.begin(), weights_.end());
        int r1 = reel(rng);
        int r2 = reel(rng);
        int r3 = reel(rng);

        if (r1 == r2 && r2 == r3)
        {
            switch (r1)
            {
            case 4:
                return 500.0 * bet; // 3x Seven
            case 3:
                return 100.0 * bet; // 3x Bar
            case 2:
                return 40.0 * bet; // 3x Bell
            case 1:
                return 10.0 * bet; // 3x Lemon
            case 0:
                return 4.0 * bet; // 3x Cherry
            }
        }

        // Consolation prize: exactly two Cherries
        int cherries = (r1 == 0) + (r2 == 0) + (r3 == 0);
        if (cherries == 2)
        {
            return 0.5 * bet;
        }

        return 0.0;
    }

    TheoreticalMetrics theoretical(double bet) const override
    {
        double totalWeight = 0.0;
        for (double w : weights_)
            totalWeight += w;

        std::array<double, 5> p{};
        for (size_t i = 0; i < 5; ++i)
            p[i] = weights_[i] / totalWeight;

        // Pairs of {probability, payout_multiplier}
        std::vector<std::pair<double, double>> outcomes = {
            {std::pow(p[4], 3), 500.0},
            {std::pow(p[3], 3), 100.0},
            {std::pow(p[2], 3), 40.0},
            {std::pow(p[1], 3), 10.0},
            {std::pow(p[0], 3), 4.0},
            {3.0 * p[0] * p[0] * (1.0 - p[0]), 0.5}};

        double ex = 0.0;
        double ex2 = 0.0;
        for (const auto &[prob, mult] : outcomes)
        {
            double payout = mult * bet;
            ex += prob * payout;
            ex2 += prob * payout * payout;
        }

        double var = ex2 - (ex * ex);
        double rtp = (ex / bet) * 100.0;
        return {ex - bet, var, std::sqrt(var), rtp, 100.0 - rtp};
    }

private:
    std::array<double, 5> weights_;
};