#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

auto should_reverse(char l, char r, int n_reversals) -> bool {
    if (l == r)
        return false;
    if (r == 'G' && n_reversals % 2 != 0)
        return true;
    if (l == 'G' && n_reversals % 2 == 0)
        return true;
    return false;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n_cows {};
    std::cin >> n_cows;

    std::string cows;
    cows.reserve(n_cows);
    std::cin >> cows;

    int n_reversals {};
    for (int i { n_cows - 1 }; i > 0; i -= 2) {
        if (should_reverse(cows[i - 1], cows[i], n_reversals)) {
            ++n_reversals;
        }
    }

    std::cout << n_reversals << '\n';
}
