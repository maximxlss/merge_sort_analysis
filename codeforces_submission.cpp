#include <functional>
#include <ranges>
#include <optional>
#include <stdexcept>
#include <initializer_list>
#include <span>
#include <cstddef>
#include <vector>
#include <iostream>

namespace {

template <typename T>
T max(const T& a, const T& b) {
    return (a > b) ? a : b;
}

template <typename R, typename Proj = std::identity>
auto max(R range, Proj proj = {}) {
    using T = std::ranges::range_value_t<R>;
    std::optional<T> max_val = std::nullopt;
    for (const auto& val : range) {
        if (!max_val || std::invoke(proj, val) > std::invoke(proj, *max_val)) {
            max_val = val;
        }
    }
    if (!max_val) {
        throw std::invalid_argument("Range is empty");
    }
    return max_val.value();
}

template <typename T, typename Proj = std::identity>
T max(std::initializer_list<T> list, Proj proj = {}) {
    return max<std::initializer_list<T>, Proj>(list, proj);
}

template <typename T>
T min(const T& a, const T& b) {
    return (a < b) ? a : b;
}

template <typename T, typename F>
void merge(std::span<T> left,
           std::span<T> right,
           std::span<T> out,
           const F& less_than) {
    std::size_t i = 0;
    std::size_t j = 0;
    std::size_t k = 0;
    while (i < left.size() && j < right.size()) {
        if (less_than(left[i], right[j])) {
            out[k++] = left[i++];
        } else {
            out[k++] = right[j++];
        }
    }
    while (i < left.size()) {
        out[k++] = left[i++];
    }
    while (j < right.size()) {
        out[k++] = right[j++];
    }
}

template <typename T, typename F>
void _insertion_sort(std::span<T> arr, const F& less_than) {
    for (std::size_t i = 1; i < arr.size(); ++i) {
        T key = arr[i];
        std::size_t j = i;
        while (j > 0 && less_than(key, arr[j - 1])) {
            arr[j] = arr[j - 1];
            --j;
        }
        arr[j] = key;
    }
}

template <std::size_t INSERTION_SORT_THRESHOLD, typename T, typename F>
void _merge_sort(std::span<T> arr, std::span<T> temp, const F& less_than) {
    if (arr.size() < 2) {
        return;
    }
    if (arr.size() <= INSERTION_SORT_THRESHOLD) {
        _insertion_sort<T, F>(arr, less_than);
        return;
    }

    auto mid = arr.size() / 2;
    _merge_sort<INSERTION_SORT_THRESHOLD>(arr.subspan(0, mid), temp.subspan(0, mid), less_than);
    _merge_sort<INSERTION_SORT_THRESHOLD>(arr.subspan(mid), temp.subspan(mid), less_than);

    merge<T, F>(arr.subspan(0, mid), arr.subspan(mid), temp, less_than);
    std::copy(temp.begin(), temp.end(), arr.begin());
}

template <std::size_t INSERTION_SORT_THRESHOLD, typename T, typename F>
void merge_sort(std::span<T> arr, const F& less_than = std::less<T>()) {
    if (arr.size() <= INSERTION_SORT_THRESHOLD) {
        _insertion_sort<T, F>(arr, less_than);
        return;
    }
    std::vector<T> temp(arr.size());
    _merge_sort<INSERTION_SORT_THRESHOLD, T, F>(arr, std::span<T>(temp), less_than);
}

} // namespace

int main() {
    std::size_t n = 0;
    std::cin >> n;

    std::vector<int> arr(n);
    for (std::size_t i = 0; i < n; ++i) {
        std::cin >> arr[i];
    }

    merge_sort<15>(std::span<int>(arr), std::less<>());

    for (const auto& val : arr) {
        std::cout << val << ' ';
    }
    std::cout << std::endl;
}
