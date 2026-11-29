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

void solve() {
    int n {}, k {};
    cin >> n >> k;
    vector<int> arr(n);
    for (auto& a : arr) {
        cin >> a;
    }

    if (k == 1) {
        cout << -1 << '\n';
        return;
    }

    auto max_first = max_element(begin(arr), begin(arr) + n - k + 1);
    auto min_second = min_element(begin(arr) + n - k + 1, end(arr));
    if (*max_first < *min_second) {
        cout << -1 << '\n';
    } else {
        cout << max_first - begin(arr) + 1 << ' ' << min_second - begin(arr) + 1 << '\n';
    }
}
