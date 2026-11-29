#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

void solve();

struct Round {
    int x {};
    int y {}; // x and y get swapped
    int guess {};
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    open_file("shell", true);

    int nSwaps {};
    cin >> nSwaps;
    vector<Round> rounds(nSwaps);
    for (auto& r : rounds) {
        cin >> r.x >> r.y >> r.guess;
        --r.x, --r.y, --r.guess;
    }

    auto sim_game = [&rounds](int shell) {
        int correct {};
        assert(shell < 3);
        array<bool, 3> shell_under {};
        shell_under[shell] = true;
        for (const auto& [x, y, guess] : rounds) {
            swap(shell_under[x], shell_under[y]);
            correct += shell_under[guess];
        }
        return correct;
    };

    int max_correct {};
    for (int s {}; s < 3; ++s) {
        max_correct = max(max_correct, sim_game(s));
    }
    cout << max_correct << '\n';
}

void solve() {}
