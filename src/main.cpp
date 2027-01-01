#include "Cube.h"
#include "Solver.h"

#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using Clock = std::chrono::steady_clock;

double BenchmarkSolve(int size, double ratio, unsigned seed, long long& calls)
{
    std::srand(seed);
    Cube cube(size);
    cube.generateLatinCube();
    cube.renameSymbols();
    cube.permuteLayers();
    cube.maskCells(ratio);
    Solver solver;
    const auto start = Clock::now();
    const bool solved = solver.solve(cube);
    const auto finish = Clock::now();
    calls = solver.calls;
    if (!solved || !cube.isCompleteAndValid())
        throw std::runtime_error("Generated puzzle could not be solved or failed validation.");
    return std::chrono::duration<double, std::milli>(finish - start).count();
}

void RunBenchmarks(const std::vector<int>& sizes, const std::vector<double>& ratios, int runs)
{
    std::filesystem::create_directories("data");
    std::ofstream file("data/benchmark.csv");
    if (!file) throw std::runtime_error("Failed to open data/benchmark.csv");
    file << "Seed,CubeSize,MaskRatio,MedianMs,Q1Ms,Q3Ms,IQRMs,MedianRecursiveCalls\n";
    constexpr unsigned baseSeed = 20270101u;
    for (int size : sizes)
        for (double ratio : ratios)
        {
            std::vector<double> times;
            std::vector<long long> calls;
            for (int run = 0; run < runs; ++run)
            {
                long long count = 0;
                times.push_back(BenchmarkSolve(size, ratio, baseSeed + static_cast<unsigned>(run), count));
                calls.push_back(count);
            }
            std::sort(times.begin(), times.end());
            std::sort(calls.begin(), calls.end());
            const auto percentile = [](const auto& values, double p) {
                const double pos = p * static_cast<double>(values.size() - 1);
                const auto lo = static_cast<std::size_t>(pos);
                const auto hi = std::min(lo + 1, values.size() - 1);
                return static_cast<double>(values[lo]) + (static_cast<double>(values[hi]) - values[lo]) * (pos - lo);
            };
            const double q1 = percentile(times, .25), median = percentile(times, .5), q3 = percentile(times, .75);
            const auto medianCalls = static_cast<long long>(percentile(calls, .5));
            file << baseSeed << ',' << size << ',' << ratio << ',' << median << ',' << q1 << ','
                 << q3 << ',' << q3-q1 << ',' << medianCalls << '\n';
            std::cout << "n=" << size << " mask=" << ratio << " median=" << median
                      << " ms IQR=" << q3-q1 << " ms calls=" << medianCalls << '\n';
        }
}

int main()
{
    try
    {
        std::filesystem::create_directories("data");
        std::vector<int> sizes{3,4,5,6,7,8,9,10};
        std::vector<double> ratios{.10,.20,.30,.40,.50,.60};
        Cube generated(4); generated.generateLatinCube(); generated.renameSymbols(); generated.permuteLayers();
        generated.saveCSV("data/generated_cube.csv");
        Cube masked(4); masked.generateLatinCube(); masked.renameSymbols(); masked.permuteLayers(); masked.maskCells(.30);
        masked.saveCSV("data/masked_cube.csv");
        Cube solved(masked);
        Solver solver;
        if (!solver.solve(solved) || !solved.isCompleteAndValid())
            throw std::runtime_error("Sample puzzle failed validation.");
        solved.saveCSV("data/solved_cube.csv");
        RunBenchmarks(sizes, ratios, 20);
        std::cout << "Benchmark complete.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
    return 0;
}
