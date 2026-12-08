#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

auto solve() -> std::pair<int, int> {
    std::size_t n {}, k {};
    std::cin >> n >> k;

    std::vector<int> arr(n);
    std::ranges::for_each(arr, [](int& num) { std::cin >> num; });

    const auto max_first = std::ranges::max_element(begin(arr), begin(arr) + n - k + 1);
    const auto min_second = std::ranges::min_element(begin(arr) + n - k + 1, end(arr));
    if (max_first != end(arr) && min_second != end(arr) && *max_first > *min_second) {
        return { max_first - begin(arr) + 1, min_second - begin(arr) + 1 };
    }
    return { -1, -1 };
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t nt {};
    std::cin >> nt;

    while (nt--) {
        const auto [i, j] = solve();
        if (i == -1) {
            std::cout << -1 << '\n';
        } else {
            std::cout << i << ' ' << j << '\n';
        }
    }

    return 0;
}
