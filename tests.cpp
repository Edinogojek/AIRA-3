#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <memory>
#include "sort.h"

// Вспомогательная структура для проверки move-семантики
struct MoveOnlyItem {
    int value;
    explicit MoveOnlyItem(int v) : value(v) {}

    MoveOnlyItem(const MoveOnlyItem&) = delete;
    MoveOnlyItem& operator=(const MoveOnlyItem&) = delete;

    MoveOnlyItem(MoveOnlyItem&&) noexcept = default;
    MoveOnlyItem& operator=(MoveOnlyItem&&) noexcept = default;
};

// Тест граничных случаев: пустой массив и 1 элемент
TEST(SortTest, EdgeCases) {
    int* empty = nullptr;
    EXPECT_NO_THROW(sort(empty, empty, [](int a, int b) { return a < b; }));

    int single[] = { 42 };
    sort(single, single + 1, [](int a, int b) { return a < b; });
    EXPECT_EQ(single[0], 42);
}

// Тест на отсортированном, обратно отсортированном и массиве из одинаковых элементов
TEST(SortTest, SpecialPatterns) {
    auto cmp = [](int a, int b) { return a < b; };

    std::vector<int> sorted(100);
    for (int i = 0; i < 100; ++i) sorted[i] = i;
    sort(sorted.data(), sorted.data() + sorted.size(), cmp);
    EXPECT_TRUE(std::is_sorted(sorted.begin(), sorted.end(), cmp));

    std::vector<int> reversed(100);
    for (int i = 0; i < 100; ++i) reversed[i] = 100 - i;
    sort(reversed.data(), reversed.data() + reversed.size(), cmp);
    EXPECT_TRUE(std::is_sorted(reversed.begin(), reversed.end(), cmp));

    std::vector<int> duplicates(100, 7);
    sort(duplicates.data(), duplicates.data() + duplicates.size(), cmp);
    EXPECT_TRUE(std::is_sorted(duplicates.begin(), duplicates.end(), cmp));
}

// Тест работы на границе порога (INSERTION_SORT_THRESHOLD)
TEST(SortTest, AroundThresholdSizes) {
    auto cmp = [](int a, int b) { return a < b; };
    std::mt19937 rng(42);

    for (int size = 2; size <= 64; ++size) {
        std::vector<int> arr(size);
        for (int& x : arr) x = rng() % 1000;

        std::vector<int> expected = arr;
        std::sort(expected.begin(), expected.end(), cmp);

        sort(arr.data(), arr.data() + arr.size(), cmp);
        EXPECT_EQ(arr, expected) << "Failed at size = " << size;
    }
}

// Тест больших случайных массивов и кастомного предиката (по убыванию)
TEST(SortTest, LargeRandomAndCustomComparator) {
    auto desc_cmp = [](int a, int b) { return a > b; };
    std::mt19937 rng(12345);
    std::vector<int> arr(10000);
    for (int& x : arr) x = rng();

    std::vector<int> expected = arr;
    std::sort(expected.begin(), expected.end(), desc_cmp);

    sort(arr.data(), arr.data() + arr.size(), desc_cmp);
    EXPECT_EQ(arr, expected);
}

// Тест нетривиальных типов (std::string)
TEST(SortTest, NonTrivialStrings) {
    std::vector<std::string> words = {
        "zebra", "apple", "mango", "banana", "cherry",
        "date", "elderberry", "fig", "grape", "kiwi",
        "lemon", "nectarine", "orange", "papaya", "quince",
        "raspberry", "strawberry", "tangerine", "watermelon"
    };
    auto cmp = [](const std::string& a, const std::string& b) { return a < b; };

    std::vector<std::string> expected = words;
    std::sort(expected.begin(), expected.end(), cmp);

    sort(words.data(), words.data() + words.size(), cmp);
    EXPECT_EQ(words, expected);
}

// Тест строгой работы move-семантики
TEST(SortTest, MoveOnlySemantics) {
    std::vector<MoveOnlyItem> items;
    std::mt19937 rng(99);
    for (int i = 0; i < 100; ++i) {
        items.emplace_back(rng() % 500);
    }

    auto cmp = [](const MoveOnlyItem& a, const MoveOnlyItem& b) {
        return a.value < b.value;
        };

    sort(items.data(), items.data() + items.size(), cmp);

    for (size_t i = 1; i < items.size(); ++i) {
        EXPECT_LE(items[i - 1].value, items[i].value);
    }
}

//int main(int argc, char** argv) {
//    ::testing::InitGoogleTest(&argc, argv);
//    return RUN_ALL_TESTS();
//}
