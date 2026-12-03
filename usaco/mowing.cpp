#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    open_file("mowing", true);

    int n_moves {};
    std::cin >> n_moves;

    std::pair<int, int> current_pos;

    const auto update_pos = [](auto& pos, char dir) -> void {
        switch (dir) {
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
            throw "switch overrun";
        }
    };

    int current_time {};
    int regrowth_time { INT_MAX }; /* answer */

    std::map<std::pair<int, int>, int> last_visited;
    for (; n_moves > 0; --n_moves) {
        char dir {};
        int off {};
        std::cin >> dir >> off;

        for (; off > 0; --off, ++current_time) {
            update_pos(current_pos, dir);

            auto it = last_visited.find(current_pos);
            if (it != std::end(last_visited)) {
                regrowth_time = std::min(regrowth_time, current_time - it->second);
            }
            last_visited[current_pos] = current_time;
        }
    }
    std::cout << (regrowth_time == INT_MAX ? -1 : regrowth_time) << '\n';
}
