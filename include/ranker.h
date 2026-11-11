#pragma once

#include <string>
#include <utility>
#include <vector>

class Indexer;

class Ranker {
private:
    double k1;
    double b;

public:
    // Configure BM25 term-frequency saturation and length normalization
    Ranker(double k1 = 1.5, double b = 0.75);

    // Return document IDs and BM25 scores in descending score order
    std::vector<std::pair<int, double>> rank(
        const std::vector<std::string>& queryTerms,
        const Indexer& indexer) const;
};
