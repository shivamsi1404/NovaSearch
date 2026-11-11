#include "ranker.h"

#include "indexer.h"

#include <algorithm>
#include <cmath>
#include <unordered_map>
#include <unordered_set>

Ranker::Ranker(double k1, double b)
    : k1(k1), b(b)
{
}


// Calculate BM25 scores for the query terms
std::vector<std::pair<int, double>> Ranker::rank(
    const std::vector<std::string>& queryTerms,
    const Indexer& indexer) const
{
    std::unordered_map<int, double> scores;
    std::unordered_set<std::string> processedTerms;

    const std::size_t documentCount = indexer.getDocumentCount();
    const double averageDocumentLength = indexer.getAverageDocumentLength();

    if (queryTerms.empty() ||
        documentCount == 0 ||
        averageDocumentLength == 0.0)
    {
        return {};
    }

    for (const std::string& term : queryTerms)
    {
        if (!processedTerms.insert(term).second)
        {
            continue;
        }

        const std::vector<Indexer::Posting>* postings =
            indexer.getPostings(term);

        if (postings == nullptr)
        {
            continue;
        }

        const int documentFrequency = indexer.getDocumentFrequency(term);
        const double idf = std::log(
            1.0 +
            (static_cast<double>(documentCount) - documentFrequency + 0.5) /
            (documentFrequency + 0.5));

        for (const Indexer::Posting& posting : *postings)
        {
            const int documentLength =
                indexer.getDocumentLength(posting.docId);

            const double lengthNormalization =
                1.0 - b +
                b * documentLength / averageDocumentLength;

            const double termFrequency = posting.termFrequency;
            const double termScore =
                (termFrequency * (k1 + 1.0)) /
                (termFrequency + k1 * lengthNormalization);

            scores[posting.docId] += idf * termScore;
        }
    }

    std::vector<std::pair<int, double>> results(
        scores.begin(), scores.end());

    std::sort(
        results.begin(),
        results.end(),
        [](const auto& left, const auto& right)
        {
            if (left.second != right.second)
            {
                return left.second > right.second;
            }

            return left.first < right.first;
        });

    return results;
}
