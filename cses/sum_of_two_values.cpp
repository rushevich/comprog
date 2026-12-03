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
    std::size_t N {};
    long long x {};

    std::cin >> N >> x;

    std::vector<std::pair<long long, std::size_t>> arr(N);
    for (std::size_t i {}; auto& p : arr) {
        std::cin >> p.first;
        p.second = i++;
    }

    std::sort(std::begin(arr), std::end(arr), std::less<> {});

    std::pair<std::size_t, std::size_t> result { UINT_MAX, UINT_MAX };
    long long current_sum {};

    std::size_t left {};
    std::size_t right {};

    for (; right < N; ++right) {
        current_sum += arr[right].first;
        while (left < right && current_sum > x) {
            current_sum -= arr[left++].first;
        }
        if (current_sum == x) {
            result.first = arr[left].second + 1;
            result.second = arr[right].second + 1;
            break;
        }
    }

    if (result.first != UINT_MAX) {
        std::cout << result.first << ' ' << result.second << '\n';
    } else {
        std::cout << "IMPOSSIBLE\n";
    }
}
