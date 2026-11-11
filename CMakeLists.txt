cmake_minimum_required(VERSION 3.20)

project(NovaSearch VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(NovaSearch
    app/main.cpp
    src/NovaSearch.cpp
    src/tokenizer.cpp
    src/indexer.cpp
    src/ranker.cpp
)

target_include_directories(NovaSearch PRIVATE include)

# Tokenizer tests
add_executable(test_tokenizer
    tests/test_tokenizer.cpp
    src/tokenizer.cpp
)

target_include_directories(test_tokenizer PRIVATE include)

# Indexer tests
add_executable(test_indexer
    tests/test_indexer.cpp
    src/indexer.cpp
    src/tokenizer.cpp
)

target_include_directories(test_indexer PRIVATE include)

# Ranker tests
add_executable(test_ranker
    tests/test_ranker.cpp
    src/ranker.cpp
    src/indexer.cpp
    src/tokenizer.cpp
)

target_include_directories(test_ranker PRIVATE include)

# Enable testing
enable_testing()

# Register tokenizer test
add_test(
    NAME TokenizerTest
    COMMAND test_tokenizer
)

add_test(
    NAME IndexerTest
    COMMAND test_indexer
)

add_test(
    NAME RankerTest
    COMMAND test_ranker
)