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
    open_file("promote", true);
    struct Stats {
        int before {};
        int after {};
    };

    array<Stats, 4> promotion_stats {};
    for (auto& stat : promotion_stats) {
        cin >> stat.before >> stat.after;
    }

    /* final stat = initial stat + promotions coming in - promotions going out */
    /* -> promotions coming in = final stat - initial stat + promotions going out */
    array<int, 3> proms_count {};
    proms_count[2] = promotion_stats[3].after - promotion_stats[3].before;
    for (int i { 1 }; i >= 0; --i) {
        proms_count[i]
            = promotion_stats[i + 1].after - promotion_stats[i + 1].before + proms_count[i + 1];
    }

    for (int c : proms_count) {
        cout << c << '\n';
    }
}

void solve() {}
