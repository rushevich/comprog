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
    int nChars{};
    cin >> nChars;
    string s;
    cin >> s;
    /* aligned = H G, misaligned = G H */

    auto is_aligned = [](char a, char b, int flip_count) {
        if (a == 'G') {
            return flip_count % 2 != 0;
        } else { /* b == 'G' */
            return flip_count % 2 == 0;
        }
    };

    int flips{};
    for (int i{nChars - 1}; i >= 1; i -= 2) {
        if (s[i] != s[i - 1]) {
            flips += !is_aligned(s[i - 1], s[i], flips);
        }
    }
    cout << flips << '\n';
}

void solve() {}
