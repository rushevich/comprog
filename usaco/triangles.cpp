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
    open_file("triangles", true);
    struct Point {
        ll x {};
        ll y {};
    };
    int N {};
    cin >> N;
    vector<Point> points(N);
    for (auto& p : points) {
        cin >> p.x >> p.y;
    }
    ll max_area {};
    for (int i {}; i < N; ++i) {
        for (int j {}; j < N; ++j) {
            for (int k {}; k < N; ++k) {
                if (i == j || i == k || j == k)
                    continue;
                const auto& p1 = points[i];
                const auto& p2 = points[j];
                const auto& p3 = points[k];
                if (p1.x == p2.x && p1.y == p3.y) {
                    const ll area = abs(p1.y - p2.y) * abs(p1.x - p3.x);
                    max_area = max(area, max_area);
                } else if (p1.x == p3.x && p1.y == p2.y) {
                    const ll area = abs(p1.y - p3.y) * abs(p1.x - p2.x);
                    max_area = max(area, max_area);
                }
            }
        }
    }
    cout << max_area << '\n';
}

void solve() {}
