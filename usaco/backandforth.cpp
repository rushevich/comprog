#include <bits/stdc++.h>

using ll = long long;
#define sci(x) static_cast<int>((x))

auto open_file(std::string name, bool usaco = true) -> void {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

constexpr std::size_t N_buckets = 10;
std::vector<int> first_buckets(N_buckets);
std::vector<int> second_buckets(N_buckets);

/* monday = 0, friday = 4 */
/* odd days, take from barn 1, bring to barn 2 */
/* 5 -> measure */

std::unordered_set<int> readings;

auto solve(int day = 1, int b1 = 1000, int b2 = 1000) -> void {
    if (day == 5) {
        readings.insert(b1);
        return;
    }

    if (day % 2 != 0) {
        for (int i {}; i < std::size(first_buckets); ++i) {
            const int chosen = first_buckets[i];
            const int milk_taken = std::min(b1, chosen);
            first_buckets.erase(std::begin(first_buckets) + i);
            second_buckets.push_back(chosen);
            solve(day + 1, b1 - milk_taken, b2 + milk_taken);
            second_buckets.pop_back();
            first_buckets.insert(std::begin(first_buckets) + i, chosen);
        }
    } else {
        for (int i {}; i < std::size(second_buckets); ++i) {
            const int chosen = second_buckets[i];
            const int milk_taken = std::min(b2, chosen);
            second_buckets.erase(std::begin(second_buckets) + i);
            first_buckets.push_back(chosen);
            solve(day + 1, b1 + milk_taken, b2 - milk_taken);
            first_buckets.pop_back();
            second_buckets.insert(std::begin(second_buckets) + i, chosen);
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    open_file("backforth");
    std::for_each(std::begin(first_buckets), std::end(first_buckets),
                  [](auto& m) { std::cin >> m; });
    std::for_each(std::begin(second_buckets), std::end(second_buckets),
                  [](auto& m) { std::cin >> m; });
    solve();
    std::cout << std::size(readings) << '\n';
}
