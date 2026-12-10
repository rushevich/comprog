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

    int N_friends {};
    std::cin >> N_friends;

    struct Friend {
        long long pos {};
        long long speed {};
    };
    std::vector<Friend> friends(N_friends);

    std::ranges::for_each(friends, [](auto& f) { std::cin >> f.pos; });
    std::ranges::for_each(friends, [](auto& f) { std::cin >> f.speed; });

    const auto can_reach = [&](double pos) {

    };
}
