#include "xoshiro.h"
#include "sort.h"
#include "generator.h"
#include "tester.h"
#include <iostream>
#include <cstdint>
#include <vector>
#include <functional>
#include <span>


int main() {
    const uint64_t seed = 123456789;
    xoshiro256ss_wrapper rand(seed);

    const std::size_t max_n = 100000;
    const ArrayGenerator generator(rand, max_n);

    auto just_merge = [](std::vector<int>& arr) {
        merge_sort<0, int, std::less<int>>(std::span<int>(arr));
    };
    Tester tester;

    std::cout << "Running merge_random..." << std::endl;
    tester.run_tests("merge_random", just_merge, generator.random);

    std::cout << "Running merge_reverse_sorted..." << std::endl;
    tester.run_tests("merge_reverse_sorted", just_merge, generator.reverse_sorted);

    std::cout << "Running merge_almost_sorted..." << std::endl;
    tester.run_tests("merge_almost_sorted", just_merge, generator.almost_sorted);

    constexpr std::size_t treshold = 64;

    auto merge_or_insertion = [](std::vector<int>& arr) {
        merge_sort<treshold, int, std::less<int>>(std::span<int>(arr));
    };

    std::cout << "Running mixed_random..." << std::endl;
    tester.run_tests("mixed_random", merge_or_insertion, generator.random);
    
    std::cout << "Running mixed_reverse_sorted..." << std::endl;
    tester.run_tests("mixed_reverse_sorted", merge_or_insertion, generator.reverse_sorted);

    std::cout << "Running mixed_almost_sorted..." << std::endl;
    tester.run_tests("mixed_almost_sorted", merge_or_insertion, generator.almost_sorted);

    tester.save_results("data");
}
