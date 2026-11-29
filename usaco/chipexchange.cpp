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
    ll nA {}, nB {};
    cin >> nA >> nB;
    ll gainedA {}, exchangedB {};
    cin >> gainedA >> exchangedB;
    ll requiredA {};
    cin >> requiredA;
    ll init { nA + nB / exchangedB * gainedA };
    if (init >= requiredA) {
        cout << 0 << '\n';
        return;
    }

    const ll deficit = requiredA - init - 1;
    ll added_chips = exchangedB - 1 - (nB % exchangedB);
    if (gainedA >= exchangedB) {
        added_chips += deficit;
    } else {
        added_chips += deficit / gainedA * exchangedB + deficit % gainedA;
    }
    cout << added_chips + 1 << '\n';
}
