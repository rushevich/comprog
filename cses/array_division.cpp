#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long long N {}, subarrays {};
    std::cin >> N >> subarrays;

    std::vector<long long> arr(N);
    std::ranges::for_each(arr, [](auto& e) { std::cin >> e; });

    const auto can_partition = [&](long long max_sum) {
        /*
         * we can be greedy and just add elements into a subarray while they can fit
         * that is because if the elements can fit into <= k subarrays, they can also fit into k
         * subarrays
         */
        long long subarrays_used {};
        long long current_subarray {};
        for (long long cost : arr) {
            if (current_subarray + cost <= max_sum) {
                /* Include the element */
                current_subarray += cost;
            } else {
                /* Need to start a new subarray */
                current_subarray = cost;
                ++subarrays_used;
            }
        }

        /* Account for the last subarray */
        return subarrays_used + 1 <= subarrays;
    };

    long long low { *std::ranges::max_element(arr) };
    long long high { std::ranges::fold_left(arr, 0, std::plus<> {}) };
    while (low < high) {
        const auto mid = std::midpoint(low, high);
        if (can_partition(mid)) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    std::cout << low << '\n';
}
