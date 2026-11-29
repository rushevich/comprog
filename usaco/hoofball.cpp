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
    struct Cow {
        int id {};
        int pos {};
    };

    open_file("hoofball", true);

    int n {};
    cin >> n;
    vector<Cow> cows(n + 1);
    for (int i { 1 }; i <= n; ++i) {
        auto& c = cows[i];
        c.id = i;
        cin >> c.pos;
    }
    cows[0].pos = -1001;
    cows.push_back(Cow { 0, 2001 });
    sort(all(cows), [](const auto& a, const auto& b) { return a.pos < b.pos; });
    vector<int> passes_to(n + 1, -1); /* passes_to[c] = b --> cow c passes to cow b */
    vector<int> in_degree(n + 1);
    for (int i { 1 }; i <= n; ++i) {
        const auto& [cur_id, cur_pos] = cows[i];
        const auto& [l_id, l_pos] = cows[i - 1];
        const auto& [r_id, r_pos] = cows[i + 1];
        if (abs(cur_pos - l_pos) <= abs(cur_pos - r_pos)) {
            passes_to[cur_id] = l_id;
            ++in_degree[l_id];
        } else {
            passes_to[cur_id] = r_id;
            ++in_degree[r_id];
        }
    }

    int count {};
    for (int i { 1 }; i <= n; ++i) {
        if (in_degree[i] == 0)
            ++count;
        else if (passes_to[i] != -1) {
            if (i < passes_to[i] && passes_to[passes_to[i]] == i && in_degree[i] == 1
                && in_degree[passes_to[i]] == 1)
                ++count;
        }
    }
    cout << count << '\n';
}

void solve() {}
