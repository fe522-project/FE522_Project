#include "../include/stress_test.h"

#include <stdexcept>

void StressTestEngine::add_scenario(const std::string& name,
                                    const std::vector<double>& shocks) {
    scenarios_.push_back({name, shocks});
}

// Current assumptions (might change):
//   index 0 = SPY   (US equity)
//   index 1 = AGG   (US bonds)
//   index 2 = BTC   (Bitcoin)
//   index 3 = TIP   (inflation-linked bonds)
// If the asset list is different, adjust it here, right now it's asset_names
void StressTestEngine::load_defaults(const std::vector<std::string>& asset_names) {
    size_t n = asset_names.size();

    // helper: shock vector that looks up each asset by name
    auto make_shock = [&](const std::string& equity_like,  double eq_shock,
                          const std::string& bond_like,    double bd_shock,
                          const std::string& btc_like,     double btc_shock,
                          const std::string& tip_like,     double tip_shock) {
        std::vector<double> s(n, 0.0);
        for (size_t i = 0; i < n; ++i) {
            const std::string& a = asset_names[i];
            if (a == equity_like) s[i] = eq_shock;
            else if (a == bond_like)   s[i] = bd_shock;
            else if (a == btc_like)    s[i] = btc_shock;
            else if (a == tip_like)    s[i] = tip_shock;
        }
        return s;
    };

    // Equity Shock: equities: -30%, bonds: -5%, BTC: -15%, TIP: -3%
    add_scenario("Equity Shock",
                 make_shock("SPY", -0.30, "AGG", -0.05, "BTC", -0.15, "TIP", -0.03));

    // Rate Shock: bonds: -10%, equities: -5%, BTC: flat, TIP: -8%
    add_scenario("Rate Shock",
                 make_shock("SPY", -0.05, "AGG", -0.10, "BTC",  0.00, "TIP", -0.08));

    // BTC Crash: BTC: -50%
    add_scenario("BTC Crash",
                 make_shock("SPY", -0.03, "AGG",  0.02, "BTC", -0.50, "TIP",  0.00));

    // Inflation Shock: TIP: +5%, equities: -10%, bonds: -8%, BTC: -5%
    add_scenario("Inflation Shock",
                 make_shock("SPY", -0.10, "AGG", -0.08, "BTC", -0.05, "TIP",  0.05));
}


std::vector<StressResult> StressTestEngine::run(const BacktestResult& result) const {
    std::vector<StressResult> results;
    results.reserve(scenarios_.size());

    for (const auto& sc : scenarios_) {
        if (sc.shocks.size() != result.final_weights.size()) {
            throw std::runtime_error(
                "StressTestEngine: shock vector size (" +
                std::to_string(sc.shocks.size()) +
                ") != final_weights size (" +
                std::to_string(result.final_weights.size()) +
                ") in scenario \"" + sc.name + "\"");
        }

        StressResult sr;
        sr.scenario_name = sc.name;
        sr.portfolio_impact = 0.0;
        sr.asset_impacts.resize(sc.shocks.size());

        for (size_t i = 0; i < sc.shocks.size(); ++i) {
            double impact = result.final_weights[i] * sc.shocks[i];
            sr.asset_impacts[i] = impact;
            sr.portfolio_impact += impact;
        }

        results.push_back(std::move(sr));
    }

    return results;
}