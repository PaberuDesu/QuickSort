#include "QuickSort.h"
#include "Array.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <functional>
#include <memory>
#include <numeric>
#include <random>
#include <string>
#include <vector>

template<typename T, typename Compare>
void checkSort(std::vector<T> data, Compare comp) {
    auto expected = data;
    std::sort(expected.begin(), expected.end(), comp);
    ::sort(data.data(), data.data() + data.size(), comp);
    EXPECT_EQ(data, expected);
}

TEST(QuickSort, EmptyAndSingle) {
    int a = 42;
    ::sort(&a, &a, std::less<int>());
    ::sort(&a, &a + 1, std::less<int>());
    EXPECT_EQ(a, 42);
    ::sort<int>(nullptr, nullptr, std::less<int>());
}

bool descending(const int& a, const int& b) { return a > b; }

TEST(QuickSort, SmallPermutations) {
    for (int n = 2; n <= 7; ++n) {
        std::vector<int> a(n);
        std::iota(a.begin(), a.end(), 0);
        do {
            checkSort(a, descending);
            auto copy = a;
            // Проверяем разбиение даже на минимальном интервале.
            quick_sort::quickSort(copy.data(), copy.data() + n, descending, 2);
            ASSERT_TRUE(std::is_sorted(copy.begin(), copy.end(), descending));
        } while (std::next_permutation(a.begin(), a.end()));
    }
}

TEST(QuickSort, AroundThreshold) {
    std::mt19937 rng(123);
    for (int n = quick_sort::insertionLimit - 1; n <= quick_sort::insertionLimit + 1; ++n) {
        std::vector<int> data(n);
        std::iota(data.begin(), data.end(), -30);
        std::shuffle(data.begin(), data.end(), rng);
        checkSort(data, descending);
    }
}

TEST(QuickSort, SortedReverseAndEqual) {
    std::vector<int> data(10000);
    std::iota(data.begin(), data.end(), 0);
    checkSort(data, std::less<int>());
    std::reverse(data.begin(), data.end());
    checkSort(data, std::less<int>());
    checkSort(std::vector<int>(10000, 7), descending);
}

TEST(QuickSort, Subrange) {
    int a[] = {99, 2, -1, 4, 0, -99};
    ::sort(a + 1, a + 5, [](int x, int y) { return x < y; });
    EXPECT_EQ(std::vector<int>(a, a + 6), (std::vector<int>{99, -1, 0, 2, 4, -99}));
}

TEST(QuickSort, Strings) {
    std::vector<std::string> words = {"", "A", "AA", "a"};
    for (int i = 0; i < 500; ++i)
        words.push_back(std::string(45, 'x') + std::to_string(i % 37));
    checkSort(words, [](const auto& a, const auto& b) { return a > b; });
}

TEST(QuickSort, MoveOnly) {
    std::vector<std::unique_ptr<int>> data;
    for (int i = 512; i > 0; --i) data.push_back(std::make_unique<int>(i));
    ::sort(data.data(), data.data() + data.size(),
           [](const auto& a, const auto& b) { return *a < *b; });
    for (int i = 0; i < 512; ++i) {
        ASSERT_NE(data[i], nullptr);
        EXPECT_EQ(*data[i], i + 1);
    }
}

TEST(QuickSort, MillionWithDuplicates) {
    std::mt19937 rng(7);
    std::vector<int> data(1000000);
    for (int& x : data) x = static_cast<int>(rng() % 10000) - 5000;
    checkSort(data, std::less<int>());
}

TEST(QuickSort, DynamicArray) {
    Array<int> a(0);
    ::sort(a, descending);
    for (int i = 0; i < 500; ++i) a.insert(i);
    ::sort(a, descending);
    ASSERT_EQ(a.size(), 500);
    for (int i = 0; i < a.size(); ++i) EXPECT_EQ(a[i], 499 - i);
}
