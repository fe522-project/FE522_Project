#include "../include/report_printer.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>


ReportPrinter::ReportPrinter(const std::string& output_dir)
    : dir_(output_dir) {
}

std::string ReportPrinter::path(const std::string& filename) const {
    // ensure trailing slash
    if (dir_.empty()) return filename;
    if (dir_.back() == '/') return dir_ + filename;
    return dir_ + "/" + filename;
}

// equity curve

void ReportPrinter::print_equity_curve(const BacktestResult& result) const {
    std::ofstream f(path("equity_curve.csv"));
    if (!f) throw std::runtime_error("Cannot open equity_curve.csv");

    f << "date,portfolio_value\n";
    f << std::fixed << std::setprecision(6);
    for (size_t i = 0; i < result.dates.size(); ++i) {
        f << result.dates[i] << "," << result.equity_curve[i] << "\n";
    }
}

// trades
void ReportPrinter::print_trades(const BacktestResult& result) const {
    std::ofstream f(path("trades.csv"));
    if (!f) throw std::runtime_error("Cannot open trades.csv");

    f << "date,asset,quantity,price,cost\n";
    f << std::fixed << std::setprecision(6);
    for (const auto& t : result.trades) {
        f << t.date  << ","
          << t.asset << ","
          << t.quantity << ","
          << t.price    << ","
          << t.cost     << "\n";
    }
}

// summary of metrics
void ReportPrinter::print_metrics(const RiskReport& rpt) const {
    std::ofstream f(path("metrics.csv"));
    if (!f) throw std::runtime_error("Cannot open metrics.csv");

    f << "metric,value\n";
    f << std::fixed << std::setprecision(8);
    f << "total_return,"         << rpt.total_return         << "\n";
    f << "annualized_return,"    << rpt.annualized_return    << "\n";
    f << "annualized_volatility," << rpt.annualized_volatility << "\n";
    f << "sharpe_ratio,"         << rpt.sharpe_ratio         << "\n";
    f << "max_drawdown,"         << rpt.max_drawdown         << "\n";
    f << "var_95,"               << rpt.var_95               << "\n";
    f << "cvar_95,"              << rpt.cvar_95              << "\n";
}

// rolling volatility
void ReportPrinter::print_rolling_vol(const BacktestResult& result,
                                      const RiskReport& rpt) const {
    std::ofstream f(path("rolling_vol.csv"));
    if (!f) throw std::runtime_error("Cannot open rolling_vol.csv");

    f << "date,rolling_volatility\n";
    f << std::fixed << std::setprecision(8);

    // rolling vol starts at index=window (21), so the date offset is 20
    int offset = static_cast<int>(result.dates.size()) -
                 static_cast<int>(rpt.rolling_volatility.size());

    for (size_t i = 0; i < rpt.rolling_volatility.size(); ++i) {
        f << result.dates[i + offset] << ","
          << rpt.rolling_volatility[i] << "\n";
    }
}

// Monte Carlo
void ReportPrinter::print_monte_carlo(const MonteCarloResult& mc) const {
    // summary row
    {
        std::ofstream f(path("monte_carlo_summary.csv"));
        if (!f) throw std::runtime_error("Cannot open monte_carlo_summary.csv");
        f << "statistic,value\n";
        f << std::fixed << std::setprecision(6);
        f << "mean,"   << mc.mean_terminal << "\n";
        f << "p5,"     << mc.p5     << "\n";
        f << "p25,"    << mc.p25    << "\n";
        f << "median," << mc.median << "\n";
        f << "p75,"    << mc.p75    << "\n";
        f << "p95,"    << mc.p95    << "\n";
    }

    // full distribution
    {
        std::ofstream f(path("monte_carlo_distribution.csv"));
        if (!f) throw std::runtime_error("Cannot open monte_carlo_distribution.csv");
        f << "terminal_value\n";
        f << std::fixed << std::setprecision(4);
        for (double v : mc.terminal_values) {
            f << v << "\n";
        }
    }
}

// stress tests
void ReportPrinter::print_stress_tests(const std::vector<StressResult>& stress,
                                       const BacktestResult& result) const {
    std::ofstream f(path("stress_tests.csv"));
    if (!f) throw std::runtime_error("Cannot open stress_tests.csv");

    f << "scenario,portfolio_impact";
    for (const auto& a : result.asset_names) {
        f << "," << a << "_impact";
    }
    f << "\n";

    f << std::fixed << std::setprecision(6);
    for (const auto& sr : stress) {
        f << sr.scenario_name << "," << sr.portfolio_impact;
        for (double ai : sr.asset_impacts) {
            f << "," << ai;
        }
        f << "\n";
    }
}


void ReportPrinter::print_all(const BacktestResult& result,
                              const RiskReport& rpt,
                              const MonteCarloResult& mc,
                              const std::vector<StressResult>& stress) const {
    print_equity_curve(result);
    print_trades(result);
    print_metrics(rpt);
    print_rolling_vol(result, rpt);
    print_monte_carlo(mc);
    print_stress_tests(stress, result);

    std::cout << "Reports written to: " << dir_ << "/\n";
}