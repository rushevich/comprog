#include <bits/stdc++.h>
#include <cassert>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

void solve();

void update(pair<int, int>& pos, char ch) {
    switch (ch) {
    case 'N':
        ++pos.second;
        break;
    case 'S':
        --pos.second;
        break;
    case 'E':
        ++pos.first;
        break;
    case 'W':
        --pos.first;
        break;
    default:
        assert(false);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    open_file("mowing", true);

    int N {};
    cin >> N;

    pair<int, int> pos;
    map<pair<int, int>, int> last_visited;
    int x { INT_MAX };
    int t {};
    for (int i {}; i < N; ++i) {
        char d {};
        int off {};
        cin >> d >> off;
        for (int s {}; s < off; ++t, ++s) {
            update(pos, d);
            auto it = last_visited.find(pos);
            if (it != std::end(last_visited)) {
                x = min(x, t - it->second);
            }
            last_visited[pos] = t;
        }
    }
    cout << (x == INT_MAX ? -1 : x) << '\n';
}

void solve() {}
