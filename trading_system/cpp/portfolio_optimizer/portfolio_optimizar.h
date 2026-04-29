#pragma once

#include <vector>
#include <string>

class OptimizationEngine {
public:
    using Matrix = std::vector<std::vector<double>>;

    std::vector<double> equalWeight(int numAssets) const;

    std::vector<double> inverseVolatility(const Matrix& returns) const;

    std::vector<double> minimumVariance(
        const Matrix& returns,
        int numCandidates = 10000
    ) const;

private:
    std::vector<double> computeVolatility(const Matrix& returns) const;

    Matrix computeCovarianceMatrix(const Matrix& returns) const;

    double portfolioVariance(
        const std::vector<double>& weights,
        const Matrix& covariance
    ) const;

    std::vector<double> normalizeWeights(const std::vector<double>& weights) const;
};