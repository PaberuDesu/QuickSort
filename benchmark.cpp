#include "QuickSort.h"
#include <algorithm>
#include <chrono>
#include <functional>
#include <fstream>
#include <random>
#include <stdexcept>
#include <vector>

using Clock = std::chrono::steady_clock;
constexpr int count = 1024;
constexpr int repeats = 9;

template<typename Sort>
double measure(std::vector<int> data, int n, Sort run) {
    auto start = Clock::now();
    for (int* p = data.data(); p != data.data() + data.size(); p += n)
        run(p, p + n);
    auto stop = Clock::now();
    for (int* p = data.data(); p != data.data() + data.size(); p += n)
        if (!std::is_sorted(p, p + n)) throw std::logic_error("Unsorted");
    return std::chrono::duration<double, std::nano>(stop - start).count() / (data.size() / n);
}

int main() {
    std::mt19937 rng(42);
    std::less<int> comp;
    auto quick = [&](int* a, int* b) { quick_sort::quickSort(a, b, comp, 2); };
    auto insertion = [&](int* a, int* b) { quick_sort::insertionSort(a, b, comp); };
    std::ofstream out("timings.csv");
    out << "n,quick_ns,insertion_ns\n";
    for (int n = 8; n <= 384; n += 8) {
        std::vector<int> data(n * count);
        double q[repeats], s[repeats];
        for (int r = 0; r < repeats; ++r) {
            for (int& x : data) x = static_cast<int>(rng() >> 1);
            if (r % 2 == 0) {
                q[r] = measure(data, n, quick);
                s[r] = measure(data, n, insertion);
            } else {
                s[r] = measure(data, n, insertion);
                q[r] = measure(data, n, quick);
            }
        }
        std::sort(q, q + repeats);
        std::sort(s, s + repeats);
        out << n << ',' << q[repeats / 2] << ',' << s[repeats / 2] << '\n';
    }
    if (!out.flush()) return 1;

    // Проверяем пороги на одних и тех же больших массивах.
    std::ofstream cutoffs("thresholds.csv");
    cutoffs << "limit,hybrid_ns\n";
    constexpr int n = 8192;
    std::vector<int> input(n * 32);
    for (int& x : input) x = static_cast<int>(rng() >> 1);
    for (int limit : {2, 8, 16, 24, 32, 40, 48, 56, 64, 80, 96, 128, 160, 192, 224, 232}) {
        double samples[repeats];
        for (double& time : samples) {
            time = measure(input, n, [&](int* a, int* b) {
                quick_sort::quickSort(a, b, comp, limit);
            });
        }
        std::sort(samples, samples + repeats);
        cutoffs << limit << ',' << samples[repeats / 2] << '\n';
    }
    return cutoffs.flush() ? 0 : 1;
}


