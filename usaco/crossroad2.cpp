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
    open_file("circlecross", true);
    array<int, 26> starts {};
    array<int, 26> ends {};
    memset(starts.data(), -1, sizeof(int) * size(starts));
    memset(ends.data(), -1, sizeof(int) * size(ends));

    for (int i {}; i < 52; ++i) {
        char ch {};
        cin >> ch;
        const int cow { ch - 'A' };
        if (starts[cow] == -1) {
            starts[cow] = i;
        } else {
            ends[cow] = i;
        }
    }
    int n_crossing {};
    for (int i {}; i < 26; ++i) {
        for (int j {}; j < 26; ++j) {
            n_crossing += starts[i] < starts[j] && starts[j] < ends[i] && ends[i] < ends[j];
        }
    }
    cout << n_crossing << '\n';
}

void solve() {}
