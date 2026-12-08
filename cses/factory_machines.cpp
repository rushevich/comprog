#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

/*
 * example: N = 3, T = 7
 * 2 3 5
 */

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    long long N_machines {}, products_needed {};

    std::cin >> N_machines >> products_needed;
    std::vector<long long> time_taken(N_machines);
    long long min_time_taken { INT_MAX };
    std::ranges::for_each(time_taken, [&](long long& t) {
        std::cin >> t;
        min_time_taken = std::min(min_time_taken, t);
    });

    /* Can make enough products given `time` amount of time */
    const auto can_make = [&](const long long time) {
        long long products_made {};
        for (long long time_needed : time_taken) {
            products_made += time / time_needed;
        }
        return products_made >= products_needed;
    };

    const auto min_time = [&] {
        long long low { 1 };
        long long high { static_cast<long long>(min_time_taken * products_needed) };
        while (low < high) {
            const auto mid = std::midpoint(low, high);
            if (can_make(mid)) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }
        return low;
    };

    std::cout << min_time() << '\n';
}
