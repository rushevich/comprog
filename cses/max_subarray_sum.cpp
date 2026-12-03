#include <bits/stdc++.h>

#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t N {};
    std::cin >> N;

    std::vector<long long> arr(N);
    std::vector<long long> prefix_sums(N + 1);
    for (std::size_t i { 1 }; auto& num : arr) {
        std::cin >> num;
        prefix_sums[i] = num + prefix_sums[i - 1];
        ++i;
    }

    long long max_subarray_sum { prefix_sums[1] };
    long long min_prefix_sum { prefix_sums[0] };

    for (std::size_t i { 1 }; i <= N; ++i) {
        max_subarray_sum = std::max(max_subarray_sum, prefix_sums[i] - min_prefix_sum);
        min_prefix_sum = std::min(min_prefix_sum, prefix_sums[i]);
    }

    std::cout << max_subarray_sum << '\n';
}
