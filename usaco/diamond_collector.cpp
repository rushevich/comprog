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
    open_file("diamond");

    std::size_t N {};
    long long max_diff {};
    std::cin >> N >> max_diff;

    std::vector<long long> diamonds(N);
    for (auto& d : diamonds) {
        std::cin >> d;
    }

    /* 1, 5, 5, 9, 10, 12, 14 */
    std::sort(std::begin(diamonds), std::end(diamonds));
    std::size_t left {};
    std::size_t right {};

    std::vector<std::size_t> max_taken(N); /* max taken if starting from this diamond */
    for (; left < N; ++left) {
        while (right < N && diamonds[left] + max_diff >= diamonds[right])
            ++right;
        max_taken[left] = right - left; /* now, right represents the first non-fitting diamond */
    }

    /*
     * intervals:
     * 0 -> 0
     * 1 -> 2
     * 2 -> 2
     * 3 -> 5
     * 4 -> 5
     * 5 -> 6
     * 6 -> 6
     */
    /*
     * we need some way to quickly fetch the best we can get at some index and higher
     * we can call this max_case_after
     * we can compute this by iterating from the back, since the only information that
     * max_case_after needs is the case max before it, and luckily we have a base case at this end
     * of max_case_after[n] = 0
     */
    std::vector<std::size_t> max_case_after(N + 1); /* last element is padding / base case */
    for (int i = N - 1; i >= 0; --i) {
        max_case_after[i] = std::max(max_taken[i], max_case_after[i + 1]);
    }

    std::size_t max_total {};
    for (std::size_t left {}; left < N; ++left) {
        max_total = std::max(max_total, max_taken[left] + max_case_after[left + max_taken[left]]);
    }

    std::cout << max_total << '\n';
}
