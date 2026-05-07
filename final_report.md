# FE522 Final Project Report

## Group Members

Robert Rodriguez, Manuel Bossi, Sahil Bahal

## AI Assistance Disclosure

We used AI tools as development support for brainstorming, code comments, debugging, report wording, and organization. The final submitted code, design choices, testing, and presentation understanding remain the responsibility of the group members.

## Architecture Overview

Our project is a modular C++17 portfolio optimization, backtesting, risk, and simulation system. Python is used only to download historical market data into `data/asset_prices.csv` and to visualize C++ output CSV files; the computational finance logic runs in C++.

Data flows through the system as follows: `CsvReader` parses the CSV file into a validated `PriceTable`, which stores dates, asset names, and adjusted prices. `BacktestEngine` owns the daily simulation loop. It creates a `Portfolio`, invests the initial capital, then calls a strategy through the abstract `RebalanceStrategy` interface on each date. `Portfolio` owns cash, holdings, transaction-cost accounting, trade logs, current value, and final weights. Each completed run returns a `BacktestResult`, which is consumed by `RiskMetrics`, `MonteCarloSimulator`, `StressTestEngine`, and `ReportPrinter`.

The demo now compares five strategies: buy-and-hold, fixed monthly rebalancing, inverse-volatility monthly rebalancing, Markowitz minimum-variance monthly rebalancing, and risk-parity monthly rebalancing. The three optimized strategies share the same `OptimizationEngine` and plug into `BacktestEngine` through derived `RebalanceStrategy` classes. The risk module writes CSV outputs plus a compact terminal risk snapshot, and `plot_results.py` turns those CSV outputs into charts.

## Mathematical Methods

The main algorithms implemented are fixed-calendar monthly rebalancing, rolling inverse-volatility allocation, Markowitz minimum-variance allocation, iterative risk-parity allocation, historical VaR/CVaR, normal-return Monte Carlo simulation, and deterministic scenario stress testing.

Daily asset returns are simple returns:

$$r_{i,t} = \frac{P_{i,t}}{P_{i,t-1}} - 1$$

Portfolio value is marked to market as cash plus shares times prices:

$$V_t = C_t + \sum_i q_{i,t}P_{i,t}$$

For rebalancing, the implementation reserves 1% of portfolio value as cash. With cash reserve rate $r_{\text{cash}} = 0.01$, trade size is:

$$\Delta q_i = \frac{w_i(1-r_{\text{cash}})V_t - q_iP_{i,t}}{P_{i,t}}$$

Transaction cost is:

$$\text{cost}_i = |\Delta q_i P_{i,t}| \times c$$

where `c` is the transaction-cost rate converted from basis points.

Inverse-volatility allocation uses:

$$w_i = \frac{1/\sigma_i}{\sum_j 1/\sigma_j}$$

where $\sigma_i$ is the sample standard deviation of recent daily returns over a 60-day lookback window.

The Markowitz minimum-variance strategy uses the covariance matrix $\Sigma$ of trailing returns and targets the global minimum-variance idea:

$$\min_w w^T\Sigma w \quad \text{s.t.} \quad \sum_i w_i = 1$$

The classroom implementation solves $\Sigma x = \mathbf{1}$ using Gaussian elimination with partial pivoting, clips negative weights to zero for long-only behavior, and normalizes the remaining weights to sum to one. This follows the mean-variance framework introduced by Markowitz (1952, https://doi.org/10.1111/j.1540-6261.1952.tb01525.x).

The risk-parity strategy approximates equal risk contribution. With marginal risk $\Sigma w$, the contribution term is based on:

$$RC_i \propto w_i(\Sigma w)_i$$

The implementation starts from equal weights and iteratively rescales weights so the asset risk contributions move toward an equal target. This follows the equal-risk-contribution idea discussed by Maillard, Roncalli, and Teiletche (2010, https://doi.org/10.3905/jpm.2010.36.4.060).

Risk metrics include total return, annualized return, annualized volatility, Sharpe ratio, maximum drawdown, historical VaR, historical CVaR, and rolling volatility. Annualized volatility is $\sigma_{\text{daily}}\sqrt{252}$, and Sharpe ratio is:

$$\text{Sharpe} = \frac{R_{\text{ann}} - R_f}{\sigma_{\text{ann}}}$$

following Sharpe's risk-adjusted performance concept (Sharpe, 1966, https://doi.org/10.1086/294846). Historical VaR sorts realized daily returns and takes the 5th percentile loss; CVaR averages the losses beyond that threshold, consistent with common market-risk practice such as RiskMetrics (1996, https://www.msci.com/research-and-insights/paper/1996-riskmetrics-technical-document).

Monte Carlo simulation estimates one-year future terminal values by fitting a normal distribution to historical daily portfolio returns, then compounding random daily returns for 252 days over 10,000 simulations. This uses the standard Monte Carlo idea of repeated random sampling (Metropolis and Ulam, 1949, https://doi.org/10.1080/01621459.1949.10483310). Stress testing applies deterministic asset shocks to final portfolio weights.

## Key Design Decisions and Trade-Offs

We used separate modules and headers instead of one large file because the project has distinct responsibilities: data loading, portfolio accounting, strategy execution, optimization, risk analysis, simulation, and reporting. This matches the course requirement for multiple interacting components and makes each class easier to test and explain.

We used inheritance and polymorphism for strategies because the backtest engine should not need `if` statements for every strategy type. It only calls `strategy.rebalance(...)`; C++ chooses the correct derived implementation at runtime. This is cleaner than hard-coding buy-and-hold, monthly rebalance, inverse-volatility, Markowitz, and risk-parity logic directly inside the engine.

We used `std::vector` and `std::string` rather than raw arrays or manual memory management. The number of assets and dates is data-dependent, so dynamic containers are appropriate. This also follows the Rule of Zero: most classes do not need custom destructors, copy constructors, or assignment operators.

CSV parsing is kept simple but defensive. The reader validates that the file has a header, at least one asset column, numeric positive prices, and consistent row dimensions before constructing the `PriceTable`.

The optimizer methods are intentionally transparent rather than industrial-grade. The minimum-variance implementation uses a linear solve plus clipping instead of a full quadratic-programming solver. The risk-parity method uses an iterative approximation instead of a more complex constrained nonlinear optimizer. These choices make the code explainable for a student C++ project while still showing multiple realistic portfolio construction approaches.

We did not use a root-finder such as Newton's method or bisection because this project does not solve nonlinear pricing equations. Where numerical work is needed, the code uses a covariance matrix, a linear-system solver, and iterative weight updates.

## Improvements Given More Time

Given more time, we would replace the minimum-variance approximation with a true constrained quadratic-programming optimizer, add stricter convergence diagnostics for risk parity, and write unit tests for each optimizer method. We would also improve Monte Carlo by bootstrapping historical returns or using fat-tailed distributions instead of normal daily returns. Finally, the CSV reader could support missing-date alignment across assets, and transaction-cost modeling could include bid-ask spread, slippage, and asset-specific costs.
