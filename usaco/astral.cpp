#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

void solve();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nT {};
    cin >> nT;
    while (nT--) {
        solve();
    }
}

constexpr auto black = 'B';
constexpr auto grey = 'G';
constexpr auto white = 'W';
void solve() {
    int N {};
    cin >> N;
    int dC {}, dR {};
    cin >> dC >> dR;
    vector<string> grid(N);
    for (auto& row : grid)
        cin >> row;

    vector<vector<bool>> has_star(N, vector<bool>(N));
    for (int r {}; r < N; ++r) {
        for (int c {}; c < N; ++c) {
            const auto pix = grid[r][c];
            if (pix != black)
                continue;
            if (c - dC < 0 || r - dR < 0) {
                cout << -1 << '\n';
                return;
            }
            has_star[r][c] = has_star[r - dR][c - dC] = true;
        }
    }

    for (int r {}; r < N; ++r) {
        for (int c {}; c < N; ++c) {
            const char pix = grid[r][c];
            if (pix == white) {
                if (!has_star[r][c])
                    continue;
                cout << -1 << '\n';
                return;
            } else if (pix == grey) {
                if (has_star[r][c])
                    continue;
                if (c - dC >= 0 && r - dR >= 0 && has_star[r - dR][c - dC])
                    continue;
                has_star[r][c] = true;
            }
        }
    }
    int star_count {};
    for_each(all(has_star),
             [&star_count](const auto& row) { star_count += count(all(row), true); });
    cout << star_count << '\n';
}
