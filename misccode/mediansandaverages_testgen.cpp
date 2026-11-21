#include "mediansandaverages.hpp"

#include <algorithm>
#include <concepts>
#include <format>
#include <iostream>
#include <random>
#include <vector>

inline auto seeder = std::random_device {};
inline auto gen = std::mt19937 { seeder() };

template <auto Min, auto Max>
    requires std::integral<decltype(Min)> and std::integral<decltype(Max)>
             and std::same_as<decltype(Min), decltype(Max)>
auto gen_num() {
    static auto dist = std::uniform_int_distribution<decltype(Min)> { Min, Max };
    return dist(gen);
}

template <auto Min, auto Max>
    requires std::floating_point<decltype(Min)> and std::floating_point<decltype(Max)>
             and std::same_as<decltype(Min), decltype(Max)>
auto gen_num() {
    static auto dist = std::uniform_real_distribution<decltype(Min)> { Min, Max };
    return dist(gen);
}

int main() {
    auto sorted_data = [] {
        std::vector<int> arr;
        int count { 50 };
        while (count--) {
            arr.push_back(gen_num<0, 100>());
        }
        std::sort(begin(arr), end(arr));
        return arr;
    }();
    std::cout << std::format("{}\n", sorted_data);
    DataDescriber<0, 100> desc;
    for (int val : sorted_data) {
        desc.update(val);
    }
    std::cout << std::format("mean: {}, median: {}\n", desc.mean(), desc.median());
    std::cout << std::format("actual median: {}\n", (sorted_data[23] + sorted_data[24]) / 2.0);
}
