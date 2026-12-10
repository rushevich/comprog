#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

struct Point {
    long long x {};
    long long y {};
};

bool operator==(const Point& p, const Point& b) { return p.x == b.x && p.y == b.y; }

std::istream& operator>>(std::istream& in, Point& p) { return in >> p.x >> p.y; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    Point init {};
    std::cin >> init;

    Point dest {};
    std::cin >> dest;

    int N {};
    std::cin >> N;
    std::string path;
    path.reserve(N);
    std::cin >> path;

    const auto reachable = [&](const long long time) {
        Point cur {};
        for (auto w : path) {
            switch (w) {
            case 'U':
                ++cur.y;
                break;
            case 'D':
                --cur.y;
                break;
            case 'R':
                ++cur.x;
                break;
            case 'L':
                --cur.x;
                break;
            }
        }
        [&](auto&... ns) { ((ns *= time / size(path)), ...); }(cur.x, cur.y);
        for (int i {}; i < time % size(path); ++i) {
            const char w { path[i] };
            switch (w) {
            case 'U':
                ++cur.y;
                break;
            case 'D':
                --cur.y;
                break;
            case 'R':
                ++cur.x;
                break;
            case 'L':
                --cur.x;
                break;
            }
        }

        cur.x += init.x;
        cur.y += init.y;
        return std::abs(cur.x - dest.x) + std::abs(cur.y - dest.y) <= time;
    };

    long long low {};
    long long high { INT64_MAX / 2 };
    while (low < high) {
        const auto mid = std::midpoint(low, high);
        if (reachable(mid)) {
            high = mid;
        } else {
            low = mid + 1;
        }
    }
    std::cout << (high == INT64_MAX / 2 ? -1 : high) << '\n';
}
