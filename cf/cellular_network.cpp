#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n_cities {}, n_cell_towers;
    std::cin >> n_cities >> n_cell_towers;

    std::vector<int> cities(n_cities), cell_towers(n_cell_towers);

    std::ranges::for_each(cities, [](int& city) { std::cin >> city; });
    std::ranges::for_each(cell_towers, [](int& tower) { std::cin >> tower; });

    int min_r {};

    for (int city_pos : cities) {
        const auto low = std::ranges::lower_bound(cell_towers, city_pos);
        if (low == end(cell_towers)) {
            min_r = std::max(min_r, std::abs(city_pos - *(low - 1)));
        } else if (low == begin(cell_towers)) {
            min_r = std::max(min_r, std::abs(city_pos - *low));
        } else {
            min_r = std::max(min_r,
                             std::min(std::abs(city_pos - *low), std::abs(city_pos - *(low - 1))));
        }
    }

    std::cout << min_r << '\n';
}
