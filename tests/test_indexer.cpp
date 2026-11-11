#include "indexer.h"

#include <cassert>
#include <cmath>
#include <iostream>

int main()
{
    Indexer indexer;

    assert(indexer.addDocument(1, "Apple apple banana"));
    assert(indexer.addDocument(2, "banana"));
    assert(indexer.getDocumentCount() == 2);
    assert(std::abs(indexer.getAverageDocumentLength() - 2.0) < 0.000001);

    const std::vector<Indexer::Posting>* applePostings =
        indexer.getPostings("apple");
    assert(applePostings != nullptr);
    assert(applePostings->size() == 1);
    assert((*applePostings)[0].docId == 1);
    assert((*applePostings)[0].termFrequency == 2);
    assert(indexer.getDocumentFrequency("apple") == 1);
    assert(indexer.getDocumentFrequency("banana") == 2);

    // Adding an existing ID replaces its old postings and length.
    assert(indexer.addDocument(1, "carrot"));
    assert(indexer.getDocumentCount() == 2);
    assert(std::abs(indexer.getAverageDocumentLength() - 1.0) < 0.000001);
    assert(indexer.getPostings("apple") == nullptr);
    assert(indexer.getPostings("carrot") != nullptr);
    assert(indexer.getDocumentFrequency("banana") == 1);

    assert(indexer.removeDocument(2));
    assert(indexer.getDocumentCount() == 1);
    assert(std::abs(indexer.getAverageDocumentLength() - 1.0) < 0.000001);
    assert(!indexer.removeDocument(2));

    // Empty documents are valid and contribute zero to total length.
    assert(indexer.addDocument(3, ""));
    assert(indexer.getDocumentCount() == 2);
    assert(std::abs(indexer.getAverageDocumentLength() - 0.5) < 0.000001);

    std::cout << "All indexer tests passed!\n";

    return 0;
}
