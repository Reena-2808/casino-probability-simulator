#pragma once

#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <string>

struct SimulationReport
{
    long long trials = 0;
    double betSize = 0.0;
    double totalWagered = 0.0;
    double totalReturned = 0.0;
    double empiricalEV = 0.0;                       // Mean net profit per trial
    double empiricalVariance = 0.0;                 // Sample variance of net profit
    double empiricalStdDev = 0.0;                   // Standard deviation of net profit
    double empiricalRTP = 0.0;                      // Return-to-Player (%)
    double rtpMarginOfError = 0.0;                  // 95% Confidence Interval (+/- %)
    double houseEdge = 0.0;                         // House Edge (%)
    double hitFrequency = 0.0;                      // % of trials with payout > 0
    std::map<double, long long> payoutDistribution; // Payout -> Count
};

class StatsEngine
{
public:
    explicit StatsEngine(double betSize) : betSize_(betSize) {}

    void recordTrial(double payout)
    {
        trials_++;
        totalWagered_ += betSize_;
        totalReturned_ += payout;

        if (payout > 0.0)
        {
            winningTrials_++;
        }

        // Net profit for this trial: X_net = payout - bet
        double netProfit = payout - betSize_;

        // Welford's online algorithm for mean and variance
        double delta = netProfit - mean_;
        mean_ += delta / static_cast<double>(trials_);
        double delta2 = netProfit - mean_;
        m2_ += delta * delta2;

        // Track discrete payout distribution (rounded to cents)
        double roundedPayout = std::round(payout * 100.0) / 100.0;
        payoutCounts_[roundedPayout]++;
    }

    SimulationReport generateReport() const
    {
        SimulationReport r;
        r.trials = trials_;
        r.betSize = betSize_;
        r.totalWagered = totalWagered_;
        r.totalReturned = totalReturned_;
        r.empiricalEV = mean_;
        r.empiricalVariance = (trials_ > 1) ? (m2_ / static_cast<double>(trials_ - 1)) : 0.0;
        r.empiricalStdDev = std::sqrt(r.empiricalVariance);
        r.empiricalRTP = (totalWagered_ > 0.0) ? (totalReturned_ / totalWagered_) * 100.0 : 0.0;
        r.houseEdge = 100.0 - r.empiricalRTP;
        r.hitFrequency = (trials_ > 0)
                             ? (static_cast<double>(winningTrials_) / static_cast<double>(trials_)) * 100.0
                             : 0.0;

        // 95% Confidence Interval for RTP via Central Limit Theorem: 1.96 * (sigma / sqrt(N)) / bet
        if (trials_ > 1 && betSize_ > 0.0)
        {
            double stdError = r.empiricalStdDev / std::sqrt(static_cast<double>(trials_));
            r.rtpMarginOfError = (1.96 * stdError / betSize_) * 100.0;
        }

        r.payoutDistribution = payoutCounts_;
        return r;
    }

    static void printDistributionHistogram(const SimulationReport &report)
    {
        std::cout << "\n  Payout Probability Distribution:\n";
        std::cout << "  " << std::string(62, '-') << "\n";
        std::cout << "  " << std::left << std::setw(12) << "Payout ($)"
                  << std::setw(12) << "Prob (%)"
                  << "Histogram\n";
        std::cout << "  " << std::string(62, '-') << "\n";

        constexpr int maxBarWidth = 35;
        for (const auto &[payout, count] : report.payoutDistribution)
        {
            double prob = static_cast<double>(count) / static_cast<double>(report.trials);
            int barLen = static_cast<int>(std::round(prob * maxBarWidth));
            if (barLen == 0 && count > 0)
                barLen = 1; // Ensure rare jackpots remain visible

            std::cout << "  $" << std::left << std::setw(11) << std::fixed << std::setprecision(2) << payout
                      << std::setw(12) << std::setprecision(4) << (prob * 100.0)
                      << std::string(barLen, '#') << " (" << count << ")\n";
        }
    }

private:
    double betSize_;
    long long trials_ = 0;
    long long winningTrials_ = 0;
    double totalWagered_ = 0.0;
    double totalReturned_ = 0.0;
    double mean_ = 0.0;
    double m2_ = 0.0;
    std::map<double, long long> payoutCounts_;
};