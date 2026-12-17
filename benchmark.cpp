#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <random>
#include "sort.h"

int main() {
    std::ofstream out("timings.csv");
    out << "size,insertion_ns,quicksort_ns\n";

    std::mt19937 rng(42);
    auto cmp = [](int a, int b) { return a < b; };

    const int MAX_N = 400;
    const int ITERATIONS = 10000;

    for (int n = 2; n <= MAX_N; ++n) {
        std::vector<std::vector<int>> test_data(ITERATIONS, std::vector<int>(n));
        for (int it = 0; it < ITERATIONS; ++it) {
            for (int j = 0; j < n; ++j) {
                test_data[it][j] = rng();
            }
        }

        auto data_ins = test_data;
        auto data_qs = test_data;

        auto start_ins = std::chrono::high_resolution_clock::now();
        for (int it = 0; it < ITERATIONS; ++it) {
            insertion_sort(data_ins[it].data(), data_ins[it].data() + n, cmp);
        }
        auto end_ins = std::chrono::high_resolution_clock::now();
        double avg_ins_ns = std::chrono::duration<double, std::nano>(end_ins - start_ins).count() / ITERATIONS;

        auto start_qs = std::chrono::high_resolution_clock::now();
        for (int it = 0; it < ITERATIONS; ++it) {
            quick_sort_pure(data_qs[it].data(), data_qs[it].data() + n, cmp);
        }
        auto end_qs = std::chrono::high_resolution_clock::now();
        double avg_qs_ns = std::chrono::duration<double, std::nano>(end_qs - start_qs).count() / ITERATIONS;

        out << n << "," << avg_ins_ns << "," << avg_qs_ns << "\n";
    }

    std::cout << "Benchmark finished. Data saved to timings.csv\n";
    return 0;
}
