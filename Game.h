#pragma once

#include <random>
#include <string>

struct TheoreticalMetrics
{
    double expectedValue; // Theoretical EV (net profit per bet)
    double variance;      // Theoretical variance of net profit
    double stdDev;        // Theoretical standard deviation
    double rtp;           // Theoretical Return-to-Player (%)
    double houseEdge;     // Theoretical House Edge (%)
};

class CasinoGame
{
public:
    virtual ~CasinoGame() = default;

    virtual std::string name() const = 0;
    virtual std::string description() const = 0;

    // Simulates a single round and returns total payout (0 on loss)
    virtual double play(double bet, std::mt19937_64 &rng) const = 0;

    // Computes exact analytical EV, Variance, StdDev, RTP, and House Edge
    virtual TheoreticalMetrics theoretical(double bet) const = 0;
};