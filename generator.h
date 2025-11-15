#pragma once

#include "xoshiro.h"
#include <vector>
#include <cstddef>
#include <algorithm>

struct ArrayGenerator {
    std::vector<int> random;
    std::vector<int> reverse_sorted;
    std::vector<int> almost_sorted;

    explicit ArrayGenerator(xoshiro256ss_wrapper& rand, std::size_t max_n) :
        random(max_n),
        reverse_sorted(max_n),
        almost_sorted(max_n)
    {
        for (std::size_t i = 0; i < max_n; ++i) {
            random[i] = int(rand.randbelow(10'000));
            reverse_sorted[i] = int(max_n - i);
            almost_sorted[i] = int(i);
        }
        for (std::size_t i = 0; i < max_n / 100; ++i) {
            const std::size_t pos1 = rand.randbelow(max_n);
            const std::size_t pos2 = rand.randbelow(max_n);
            std::swap(almost_sorted[pos1], almost_sorted[pos2]);
        }
    }
};
