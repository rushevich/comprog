#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

const auto upper_bound = [](const auto& range, const auto target) {
    auto left = std::begin(range);
    auto right = std::end(range);
    while (left < right) {
        const auto mid = left + (right - left) / 2;
        /* we want the first element that is ordered after target */
        /* so we should check if mid > target */
        /* if it is, it could be our answer, so we should keep that index */
        if (*mid > target) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    return left;
};

const auto lower_bound = [](const auto& range, const auto target) {
    auto left = std::begin(range);
    auto right = std::end(range);
    while (left < right) {
        const auto mid = left + (right - left) / 2;
        /* we want the first element that is not ordered before target */
        /* that is, the first element mid >= target */
        if (*mid >= target) {
            right = mid;
        } else { /* mid < target, this is not a viable pos, so we can drop it*/
            left = mid + 1;
        }
    }
    return right;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    open_file("haybales");
    std::size_t N {}, N_Q {};
    std::cin >> N >> N_Q;
    std::vector<int> haybale_positions(N);

    std::for_each(std::begin(haybale_positions), std::end(haybale_positions),
                  [](auto& pos) { std::cin >> pos; });

    std::sort(std::begin(haybale_positions), std::end(haybale_positions));

    for (; N_Q != 0; --N_Q) {
        int left {}, right {};
        std::cin >> left >> right;
        auto left_found = lower_bound(haybale_positions, left);
        auto right_found = upper_bound(haybale_positions, right);
        std::cout << (right_found - left_found) << '\n';
    }
}
