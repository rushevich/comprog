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
    int N {};
    cin >> N;
    vector<int> current(N);
    vector<int> target(N);
    for (auto& num : current) {
        cin >> num;
        --num;
    }
    for (auto& num : target) {
        cin >> num;
        --num;
    }
    int move_count {};
    int front_i {};
    vector<bool> moved(N);
    for (int t : target) {
        while (front_i < N && moved[current[front_i]])
            ++front_i;

        if (t == current[front_i]) {
            ++front_i;
        } else {
            moved[t] = true;
            ++move_count;
        }
    }
    cout << move_count << '\n';
}

void solve() {}
