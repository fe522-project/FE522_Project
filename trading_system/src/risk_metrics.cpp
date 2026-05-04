#include "../include/risk_metrics.h"

#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>

// ------------------------------------------------------------------
// helpers
// ------------------------------------------------------------------

double RiskMetrics::mean(const std::vector<double>& v) {
    if (v.empty()) return 0.0;
    double sum = std::accumulate(v.begin(), v.end(), 0.0);
    return sum / static_cast<double>(v.size());
}

double RiskMetrics::stddev(const std::vector<double>& v, double m) {
    if (v.size() < 2) return 0.0;
    double sq_sum = 0.0;
    for (double x : v) {
        double diff = x - m;
        sq_sum += diff * diff;
    }
    return std::sqrt(sq_sum / static_cast<double>(v.size() - 1)); // sample std dev
}

double RiskMetrics::compute_max_drawdown(const std::vector<double>& equity) {
    if (equity.size() < 2) return 0.0;

    double peak = equity.front();
    double max_dd = 0.0;

    for (size_t i = 1; i < equity.size(); ++i) {
        if (equity[i] > peak) {
            peak = equity[i];            // new high-water mark
        }
        double dd = (peak - equity[i]) / peak;
        if (dd > max_dd) {
            max_dd = dd;
        }
    }
    return max_dd;
}

double RiskMetrics::compute_var(const std::vector<double>& returns, double alpha) {
    // historical VaR: sort returns ascending, pick the (alpha * N)-th value
    std::vector<double> sorted(returns);
    std::sort(sorted.begin(), sorted.end());

    size_t idx = static_cast<size_t>(std::floor(alpha * sorted.size()));
    if (idx >= sorted.size()) idx = sorted.size() - 1;

    return -sorted[idx];   // return as positive loss
}

double RiskMetrics::compute_cvar(const std::vector<double>& returns, double var_threshold) {
    // average of all returns <= -var_threshold  (var_threshold is positive)
    double sum = 0.0;
    int    count = 0;
    for (double r : returns) {
        if (r <= -var_threshold) {
            sum += r;
            ++count;
        }
    }
    return (count > 0) ? -(sum / count) : var_threshold;
}

std::vector<double> RiskMetrics::compute_rolling_vol(const std::vector<double>& returns,
                                                     int window) {
    std::vector<double> rolling;
    if (static_cast<int>(returns.size()) < window) return rolling;

    rolling.reserve(returns.size() - window + 1);

    for (size_t i = window; i <= returns.size(); ++i) {
        // slice [i-window, i)
        double m = 0.0;
        for (size_t j = i - window; j < i; ++j) m += returns[j];
        m /= window;

        double sq = 0.0;
        for (size_t j = i - window; j < i; ++j) {
            double d = returns[j] - m;
            sq += d * d;
        }
        double vol = std::sqrt(sq / (window - 1)) * std::sqrt(252.0);
        rolling.push_back(vol);
    }
    return rolling;
}

// ------------------------------------------------------------------
// main compute
// ------------------------------------------------------------------

RiskReport RiskMetrics::compute(const BacktestResult& result,
                                double risk_free_rate) const {
    if (result.equity_curve.size() < 2) {
        throw std::runtime_error("RiskMetrics: equity curve too short");
    }

    RiskReport rpt{};

    // --- total return ---
    rpt.total_return = (result.equity_curve.back() / result.equity_curve.front()) - 1.0;

    // --- annualised return ---
    double num_days = static_cast<double>(result.equity_curve.size() - 1);
    rpt.annualized_return = std::pow(1.0 + rpt.total_return, 252.0 / num_days) - 1.0;

    // --- annualised volatility ---
    double mu = mean(result.daily_returns);
    double daily_vol = stddev(result.daily_returns, mu);
    rpt.annualized_volatility = daily_vol * std::sqrt(252.0);

    // --- Sharpe ratio ---
    if (rpt.annualized_volatility > 1e-12) {
        rpt.sharpe_ratio = (rpt.annualized_return - risk_free_rate) / rpt.annualized_volatility;
    } else {
        rpt.sharpe_ratio = 0.0;
    }

    // --- max drawdown ---
    rpt.max_drawdown = compute_max_drawdown(result.equity_curve);

    // --- VaR & CVaR at 95% ---
    rpt.var_95  = compute_var(result.daily_returns, 0.05);
    rpt.cvar_95 = compute_cvar(result.daily_returns, rpt.var_95);

    // --- rolling volatility (21-day window) ---
    rpt.rolling_volatility = compute_rolling_vol(result.daily_returns, 21);

    return rpt;
}