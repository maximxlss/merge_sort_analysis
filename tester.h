#pragma once

#include <map>
#include <string>
#include <cstddef>
#include <chrono>
#include <vector>
#include <algorithm>
#include <span>
#include <ranges>
#include <filesystem>
#include <fstream>

struct TestResult {
    std::map<std::size_t, double> size_to_time;    
};

struct Tester {
    std::map<std::string, TestResult> tests;

    template <typename F>
    double run_one_sample(F sort, std::span<const int> vec) {
        std::vector<int> vec_copy(vec.begin(), vec.end());
        auto start = std::chrono::high_resolution_clock::now();
        sort(vec_copy);
        auto end = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(end - start).count();
    }

    template <typename F>
    double run_samples_for_span(F sort, std::span<const int> vec) {
        std::vector<double> times;
        for (int i = 0; i < 15; ++i) {
            times.push_back(run_one_sample(sort, vec));
        }
        // median since WSL time skews for me
        std::ranges::sort(times);
        return times[times.size() / 2];
    }

public:
    Tester() = default;

    template <typename F>
    void run_tests(const std::string& name, F sort, std::span<const int> source_vector) {
        TestResult result;
        for (std::size_t n = 500; n <= source_vector.size(); n += 100) {
            result.size_to_time[n] = run_samples_for_span(sort, source_vector.subspan(0, n));
        }
        tests[name] = result;
    }

    void save_results(const std::filesystem::path& path) {
        std::filesystem::create_directories(path);
        for (const auto& [test_name, result] : tests) {
            std::ofstream out(path / (test_name + ".csv"));
            out << "size,time\n";
            for (const auto& [size, time] : result.size_to_time) {
                out << size << "," << time << "\n";
            }
        }
    }
};
