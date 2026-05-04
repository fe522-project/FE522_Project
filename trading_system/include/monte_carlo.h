#ifndef MONTE_CARLO_H
#define MONTE_CARLO_H

#include "backtest_result.h"
#include <vector>

// MonteCarloResult: distribution summary + raw terminal values.
struct MonteCarloResult {
    double mean_terminal;
    double p5;
    double p25;
    double median;
    double p75;
    double p95;
    std::vector<double> terminal_values;  // one per simulation
};

// MonteCarloSimulator
class MonteCarloSimulator {
public:
    MonteCarloResult simulate(const BacktestResult& result,
                              int num_simulations = 10000,
                              int horizon_days    = 252,
                              unsigned int seed   = 0) const;

private:
    static double percentile(std::vector<double>& sorted_vals, double p);
};

#endif // MONTE_CARLO_H