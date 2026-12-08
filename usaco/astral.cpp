#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

constexpr auto white = 'W';
constexpr auto grey = 'G';
constexpr auto black = 'B';

auto solve() -> int {
    int N {}, dx {}, dy {};
    std::cin >> N >> dx >> dy;

    std::vector<std::vector<int>> has_star(N, std::vector<int>(N));
    std::vector<std::string> grid(N, std::string(N, ' '));

    for (auto& row : grid) {
        std::cin >> row;
    }

    for (int y {}; y < N; ++y) {
        for (int x {}; x < N; ++x) {
            if (grid[y][x] != black) {
                continue;
            }
            const int ny = y - dy;
            const int nx = x - dx;
            if (nx < 0 || ny < 0) {
                return -1;
            }
            has_star[y][x] = has_star[ny][nx] = true;
        }
    }

    for (int y {}; y < N; ++y) {
        for (int x {}; x < N; ++x) {
            if (grid[y][x] == black) {
                continue;
            }
            const int ny = y - dy;
            const int nx = x - dx;
            if (grid[y][x] == grey) {
                if (has_star[y][x] || (ny >= 0 && nx >= 0 && has_star[ny][nx])) {
                    continue;
                }
                has_star[y][x] = true;
            } else if (grid[y][x] == white) {
                if (has_star[y][x]) {
                    return -1;
                }
            }
        }
    }

    int result {};
    std::for_each(begin(has_star), end(has_star), [&result](const auto& row) {
        result += std::accumulate(begin(row), end(row), 0, std::plus<> {});
    });
    return result;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t nt {};
    std::cin >> nt;

    while (nt--) {
        std::cout << solve() << '\n';
    }
}
