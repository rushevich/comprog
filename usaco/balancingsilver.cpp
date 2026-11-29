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
    open_file("balancing", true);
    struct Points {
        int x {};
        int y {};
    };
    int N {};
    cin >> N;
    set<int> xrays;
    vector<Points> points(N);
    for (auto& [px, py] : points) {
        cin >> px >> py;
        xrays.insert(px + 1);
    }

    sort(all(points), [](const auto& a, const auto& b) { return a.y < b.y; });
    int M { INT_MAX };
    for (int x : xrays) {
        array<int, 4> counts {};
        /* 0 1
         * 2 3
         */
        for (const auto& [px, py] : points) {
            if (px < x)
                counts[0]++;
            else
                counts[1]++;
        }
        for (int i {}; i < N;) {
            int cur_y { points[i].y };
            while (i < N && cur_y == points[i].y) {
                if (points[i].x < x) {
                    --counts[0];
                    ++counts[2];
                } else {
                    --counts[1];
                    ++counts[3];
                }
                ++i;
            }
            M = min(M, *max_element(all(counts)));
        }
    }
    cout << M << '\n';
}

void solve() {}
