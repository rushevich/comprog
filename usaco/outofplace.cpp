#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

template <typename Range, typename UnaryFunc> void for_each_r(Range& r, UnaryFunc f) {
    for (auto it = begin(r); it != end(r); ++it) {
        f(*it);
    }
}

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    open_file("outofplace");

    std::size_t N {};
    std::cin >> N;

    std::vector<int> cows(N);
    for_each_r(cows, [](auto& c) { std::cin >> c; });

    std::vector<int> sorted_cows { cows };
    std::sort(begin(sorted_cows), end(sorted_cows));

    int diff_count {};
    for (std::size_t i {}; i < N; ++i) {
        diff_count += cows[i] != sorted_cows[i];
    }

    std::cout << diff_count - 1 << '\n';
}
