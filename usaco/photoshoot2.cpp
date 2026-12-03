#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t n_cows {};
    std::cin >> n_cows;

    std::vector<int> cows(n_cows);
    std::vector<int> desired_order(n_cows);
    for (auto& cow : cows) {
        std::cin >> cow;
        --cow; /* 0-based indexing */
    }

    for (auto& cow : desired_order) {
        std::cin >> cow;
        --cow;
    }

    int move_count {};
    std::vector<int> cow_moved(n_cows); /* cow_moved [c] = true -> cow c was moved */
    std::size_t front {};

    for (std::size_t i {}; i < n_cows; ++i) {
        while (front < n_cows && cow_moved[cows[front]]) {
            ++front;
        }
        if (cows[front] == desired_order[i]) {
            ++front;
        } else {
            ++move_count;
            cow_moved[desired_order[i]] = 1;
        }
    }
    std::cout << move_count << '\n';
}
