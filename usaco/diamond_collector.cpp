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

    long long N_diamonds {}, max_diff {};

    std::cin >> N_diamonds >> max_diff;

    const auto diamonds = [&N_diamonds] {
        std::vector<long long> out(N_diamonds);
        std::for_each(begin(out), end(out), [](auto& dia) { std::cin >> dia; });
        std::sort(begin(out), end(out));
        return out;
    }();

    std::vector<long long> can_take(N_diamonds);
    std::size_t left {}, right {};
    for (; left < N_diamonds; ++left) {
        const auto diamond = diamonds[left];
        while (right < N_diamonds && std::abs(diamonds[right] - diamond) <= max_diff)
            ++right;
        can_take[left] = right - left;
    }

    std::vector<long long> max_taken_after(N_diamonds + 1);
    for (std::ptrdiff_t i { N_diamonds - 1 }; i >= 0; --i) {
        max_taken_after[i] = std::max(max_taken_after[i + 1], can_take[i]);
    }

    long long total_taken {};
    for (std::size_t i {}; i < N_diamonds; ++i) {
        total_taken = std::max(total_taken, can_take[i] + max_taken_after[i + can_take[i]]);
    }

    std::cout << total_taken << '\n';
}
