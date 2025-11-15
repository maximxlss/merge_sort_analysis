#pragma once

#include <cstdint>
#include <cstddef>
#include <bit>
#include <cmath>

// The "xoshiro256** 1.0" generator.
// C++ port by Arthur O'Dwyer (2021).
// Based on the C version by David Blackman and Sebastiano Vigna (2018),
// https://prng.di.unimi.it/xoshiro256starstar.c

struct xoshiro256ss {
    uint64_t s[4] {};

    static constexpr uint64_t splitmix64(uint64_t& x) {
        uint64_t z = (x += 0x9e3779b97f4a7c15uLL);
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9uLL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebuLL;
        return z ^ (z >> 31);
    }

    constexpr explicit xoshiro256ss() : xoshiro256ss(0) {}

    constexpr explicit xoshiro256ss(uint64_t seed) {
        s[0] = splitmix64(seed);
        s[1] = splitmix64(seed);
        s[2] = splitmix64(seed);
        s[3] = splitmix64(seed);
    }

    using result_type = uint64_t;
    static constexpr uint64_t min() { return 0; }
    static constexpr uint64_t max() { return uint64_t(-1); }

    static constexpr uint64_t rotl(uint64_t x, int k) {
        return (x << k) | (x >> (64 - k));
    }

    constexpr uint64_t operator()() {
        uint64_t result = rotl(s[1] * 5, 7) * 9;
        uint64_t t = s[1] << 17;
        s[2] ^= s[0];
        s[3] ^= s[1];
        s[1] ^= s[2];
        s[0] ^= s[3];
        s[2] ^= t;
        s[3] = rotl(s[3], 45);
        return result;
    }
};

// end of xoshiro256** implementation

struct xoshiro256ss_wrapper {
    xoshiro256ss rand;
    uint64_t entropy = 0;
    std::size_t bits_in_entropy = 0;

    explicit xoshiro256ss_wrapper(uint64_t seed) : rand(seed) {}

    [[nodiscard]] uint64_t randbits(std::size_t bits) {
        if (bits == 0) {
            return 0;
        } else if (bits == 64) {
            return rand();
        }
        uint64_t result = 0;
        if (bits_in_entropy < bits) {
            bits -= bits_in_entropy;
            result = entropy << bits;
            entropy = rand();
            bits_in_entropy = 64;
        }
        result |= entropy & ((uint64_t(1) << bits) - 1);
        entropy >>= bits;
        bits_in_entropy -= bits;
        return result;
    }

    [[nodiscard]] uint64_t randbelow(uint64_t upper_bound) {
        if (upper_bound <= 1) {
            return 0;
        }
        const std::size_t bits = std::bit_width(upper_bound - 1);
        uint64_t result = 0;
        for (;;) {
            result = randbits(bits);
            if (result < upper_bound) [[likely]] {
                break;
            }
        }
        return result;
    }

    [[nodiscard]] double random_double() {
        return std::ldexp(double(randbits(52)), -52);
    }
};
