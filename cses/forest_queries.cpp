#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}
struct Corner {
    std::size_t x {};
    std::size_t y {};
};

auto operator>>(std::istream& in, Corner& c) -> std::istream& {
    in >> c.y;
    in >> c.x;
    return in;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::size_t forest_size {}, n_queries {};
    std::cin >> forest_size >> n_queries;

    std::vector<std::vector<int>> trees_in_rectangle(forest_size + 1,
                                                     std::vector<int>(forest_size + 1));
    for (std::size_t r { 1 }; r <= forest_size; ++r) {
        for (std::size_t c { 1 }; c <= forest_size; ++c) {
            char sq {};
            std::cin >> sq;
            const int tree = sq == '*';
            trees_in_rectangle[r][c] = tree + trees_in_rectangle[r - 1][c]
                                       + trees_in_rectangle[r][c - 1]
                                       - trees_in_rectangle[r - 1][c - 1];
        }
    }

    for (std::size_t q {}; q < n_queries; ++q) {
        Corner c1, c2;
        std::cin >> c1 >> c2;

        const int query_result = trees_in_rectangle[c2.y][c2.x] - trees_in_rectangle[c2.y][c1.x - 1]
                                 - trees_in_rectangle[c1.y - 1][c2.x]
                                 + trees_in_rectangle[c1.y - 1][c1.x - 1];
        std::cout << query_result << '\n';
    }

    return EXIT_SUCCESS;
}
