#include "../include/monte_carlo.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <stdexcept>

double MonteCarloSimulator::percentile(std::vector<double>& v, double p) {
    if (v.empty()) return 0.0;
    size_t idx = static_cast<size_t>(std::floor(p * v.size()));
    if (idx >= v.size()) idx = v.size() - 1;
    return v[idx];
}

// simulate
MonteCarloResult MonteCarloSimulator::simulate(const BacktestResult& result,
                                               int num_simulations,
                                               int horizon_days,
                                               unsigned int seed) const {
    if (result.daily_returns.size() < 2) {
        throw std::runtime_error("MonteCarloSimulator: not enough return data");
    }

    // --- fit normal distribution to historical daily returns ---
    double sum = std::accumulate(result.daily_returns.begin(),
                                 result.daily_returns.end(), 0.0);
    double mu = sum / result.daily_returns.size();

    double sq_sum = 0.0;
    for (double r : result.daily_returns) {
        double d = r - mu;
        sq_sum += d * d;
    }
    double sigma = std::sqrt(sq_sum / (result.daily_returns.size() - 1));

    // --- random engine ---
    std::mt19937 gen;
    if (seed != 0) {
        gen.seed(seed);               // reproducible runs for testing
    } else {
        std::random_device rd;
        gen.seed(rd());
    }
    std::normal_distribution<double> dist(mu, sigma);

    // --- run simulations ---
    double start_value = result.equity_curve.back();

    std::vector<double> terminals(num_simulations);

    for (int i = 0; i < num_simulations; ++i) {
        double value = start_value;
        for (int d = 0; d < horizon_days; ++d) {
            value *= (1.0 + dist(gen));
        }
        terminals[i] = value;
    }

    // --- compute percentiles ---
    std::vector<double> sorted(terminals);
    std::sort(sorted.begin(), sorted.end());

    MonteCarloResult out;
    out.terminal_values = std::move(terminals);
    out.mean_terminal   = std::accumulate(sorted.begin(), sorted.end(), 0.0)
                          / sorted.size();
    out.p5     = percentile(sorted, 0.05);
    out.p25    = percentile(sorted, 0.25);
    out.median = percentile(sorted, 0.50);
    out.p75    = percentile(sorted, 0.75);
    out.p95    = percentile(sorted, 0.95);

    return out;
}