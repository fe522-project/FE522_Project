#ifndef RISK_METRICS_H
#define RISK_METRICS_H

#include "backtest_result.h"
#include <vector>

// RiskReport: holds every metric computed by RiskMetrics.
struct RiskReport {
    double total_return;
    double annualized_return;
    double annualized_volatility;
    double sharpe_ratio;
    double max_drawdown;
    double var_95;
    double cvar_95;
    std::vector<double> rolling_volatility;
};

// BacktestResult and get back a full RiskReport.
class RiskMetrics {
public:
    RiskReport compute(const BacktestResult& result,
                       double risk_free_rate = 0.0) const;

private:
    static double mean(const std::vector<double>& v);
    static double stddev(const std::vector<double>& v, double m);
    static double compute_max_drawdown(const std::vector<double>& equity);
    static double compute_var(const std::vector<double>& returns, double alpha);
    static double compute_cvar(const std::vector<double>& returns, double var_threshold);
    static std::vector<double> compute_rolling_vol(const std::vector<double>& returns,
                                                   int window = 21);
};

#endif