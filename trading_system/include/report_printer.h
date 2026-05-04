#ifndef REPORT_PRINTER_H
#define REPORT_PRINTER_H

#include "backtest_result.h"
#include "risk_metrics.h"
#include "monte_carlo.h"
#include "stress_test.h"

#include <string>
#include <vector>


// output directory.  Python scripts can then read these for

class ReportPrinter {
public:
    explicit ReportPrinter(const std::string& output_dir);

    void print_equity_curve(const BacktestResult& result) const;
    void print_trades(const BacktestResult& result) const;
    void print_metrics(const RiskReport& rpt) const;
    void print_rolling_vol(const BacktestResult& result,
                           const RiskReport& rpt) const;
    void print_monte_carlo(const MonteCarloResult& mc) const;
    void print_stress_tests(const std::vector<StressResult>& stress,
                            const BacktestResult& result) const;

    void print_all(const BacktestResult& result,
                   const RiskReport& rpt,
                   const MonteCarloResult& mc,
                   const std::vector<StressResult>& stress) const;

private:
    std::string dir_;
    std::string path(const std::string& filename) const;
};

#endif