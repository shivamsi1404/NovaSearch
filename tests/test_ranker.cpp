#include "indexer.h"
#include "ranker.h"
#include "tokenizer.h"

#include <cassert>
#include <cmath>
#include <iostream>
#include <vector>

int main()
{
    Indexer indexer;
    Tokenizer tokenizer;
    Ranker ranker;

    indexer.addDocument(1, "apple apple banana");
    indexer.addDocument(2, "apple banana banana banana");
    indexer.addDocument(3, "banana");

    const std::vector<std::pair<int, double>> appleResults =
        ranker.rank(tokenizer.tokenize("apple"), indexer);

    assert(appleResults.size() == 2);
    assert(appleResults[0].first == 1);
    assert(appleResults[1].first == 2);
    assert(appleResults[0].second > appleResults[1].second);

    const std::vector<std::pair<int, double>> bananaResults =
        ranker.rank(tokenizer.tokenize("banana"), indexer);

    assert(bananaResults.size() == 3);
    assert(bananaResults[0].first == 2);
    assert(bananaResults[0].second > bananaResults[1].second);
    assert(bananaResults[1].second > bananaResults[2].second);

    const std::vector<std::pair<int, double>> repeatedQueryResults =
        ranker.rank(tokenizer.tokenize("apple apple"), indexer);

    assert(repeatedQueryResults == appleResults);
    assert(ranker.rank({}, indexer).empty());
    assert(ranker.rank(tokenizer.tokenize("missing"), indexer).empty());

    Indexer emptyIndexer;
    assert(ranker.rank(tokenizer.tokenize("apple"), emptyIndexer).empty());

    std::cout << "All ranker tests passed!\n";

    return 0;
}
