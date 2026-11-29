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
    open_file("factory", true);
    int N {};
    cin >> N;
    vector<vector<int>> neighbors_of(N);
    for (int i {}; i < N - 1; ++i) {
        int from {}, to {};
        cin >> from >> to;
        neighbors_of[--from].push_back(--to);
    }

    int first { -1 };
    int num_no_outs {};
    for (int i {}; i < N; ++i) {
        first = num_no_outs == 0 && size(neighbors_of[i]) == 0 ? i : first;
        num_no_outs += size(neighbors_of[i]) == 0;
    }
    cout << (num_no_outs == 1 ? first + 1 : -1) << '\n';
}

void solve() {}
