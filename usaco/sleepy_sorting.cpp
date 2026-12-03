#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

template <typename Range> int find_last_unsorted_cow(const Range& arr) {
    int start = static_cast<int>(std::size(arr)) - 2;
    for (; start >= 0; --start) {
        if (arr[start] > arr[start + 1])
            break;
    }

    return start;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    open_file("sleepy", true);

    int n_cows {};
    std::cin >> n_cows;

    std::vector<int> cows(n_cows);
    for (auto& c : cows) {
        std::cin >> c;
    }

    std::cout << find_last_unsorted_cow(cows) + 1 << '\n';
}
