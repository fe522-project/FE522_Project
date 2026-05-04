#ifndef BACKTEST_RESULT_H
#define BACKTEST_RESULT_H

#include <string>
#include <vector>


// Confirm field names with Manuel once the engine is pushed.
struct Trade {
    std::string date;
    std::string asset;
    double quantity;
    double price;
    double cost;
};

// BacktestResult: output of the backtest engine.
// This struct is OWNED by the backtest module — this file is a
// temporary local copy so the risk module can compile standalone.
// Replace with #include "backtest_engine.h" (or wherever Manuel
// puts the real definition) once the repo has it.

struct BacktestResult {
    std::vector<std::string> dates;
    std::vector<double>      equity_curve;
    std::vector<double>      daily_returns;
    std::vector<Trade>       trades;
    std::vector<std::string> asset_names;
    std::vector<double>      final_weights;
    double                   total_turnover;
};

#endif