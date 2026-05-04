#ifndef STRESS_TEST_H
#define STRESS_TEST_H

#include "backtest_result.h"
#include <string>
#include <vector>


struct StressScenario {
    std::string          name;
    std::vector<double>  shocks;  // same length as final_weights
};


struct StressResult {
    std::string scenario_name;
    double      portfolio_impact;   // negative = loss
    std::vector<double> asset_impacts;  // per-asset contribution
};


class StressTestEngine {
public:
    void add_scenario(const std::string& name,
                      const std::vector<double>& shocks);

    std::vector<StressResult> run(const BacktestResult& result) const;

    void load_defaults(const std::vector<std::string>& asset_names);

private:
    std::vector<StressScenario> scenarios_;
};

#endif