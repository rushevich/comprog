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
    const int N = [] {
        int out {};
        std::cin >> out;
        return out;
    }();

    std::vector<int> cows(N);
    std::vector<int> desired_order(N);
    std::for_each(begin(cows), end(cows), [](auto& e) {
        std::cin >> e;
        --e;
    });
    std::for_each(begin(desired_order), end(desired_order), [](auto& o) {
        std::cin >> o;
        --o;
    });

    std::vector<int> moved(N);
    int moves {};
    int front_i {};
    for (int cow : desired_order) {
        while (front_i < N && moved[cows[front_i]]) {
            ++front_i;
        }
        if (cow == cows[front_i]) {
            ++front_i;
        } else {
            ++moves;
            moved[cow] = true;
        }
    }
    std::cout << moves << '\n';
}
