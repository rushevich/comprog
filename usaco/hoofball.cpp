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

    open_file("hoofball", true);

    int n_cows {};
    std::cin >> n_cows;

    struct Cow {
        int pos { -1 };
        int id { -1 };
    };
    std::vector<Cow> cows(n_cows + 2);

    for (int id {}; id < n_cows; ++id) {
        auto& cow = cows[id + 1];
        std::cin >> cow.pos;
        cow.id = id;
    }

    cows.back().pos = 2001;
    cows.front().pos = -1001;

    std::sort(std::begin(cows), std::end(cows),
              [](const auto& a, const auto& b) { return a.pos < b.pos; });

    std::vector<int> passes_to(n_cows);
    std::vector<int> in_degrees(n_cows, 0);
    for (int cow_id {}; cow_id < n_cows; ++cow_id) {
        const int index = cow_id + 1;
        const auto& [prev_pos, prev_id] = cows[index - 1];
        const auto& [pos, id] = cows[index];
        const auto& [next_pos, next_id] = cows[index + 1];

        if (std::abs(pos - prev_pos) <= std::abs(pos - next_pos)) {
            passes_to[id] = prev_id;
            in_degrees[prev_id]++;
        } else {
            passes_to[id] = next_id;
            in_degrees[next_id]++;
        }
    }

    int must_pass = std::count(std::begin(in_degrees), std::end(in_degrees), 0);

    /* Now we check for cycles */
    for (int i {}; i < n_cows; ++i) {
        if (passes_to[i] == -1)
            continue;
        if (passes_to[passes_to[i]] == i && i < passes_to[i]) {
            int to_cow { passes_to[i] };
            must_pass += in_degrees[i] == 1 && in_degrees[to_cow] == 1;
        }
    }

    std::cout << must_pass << '\n';
}
