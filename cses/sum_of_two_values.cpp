#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

void solve();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    std::size_t N {};
    std::cin >> N;

    long long x {}; /* target */
    std::cin >> x;

    std::vector<std::pair<long long, std::size_t>> arr(N);

    for (std::size_t i {}; auto& p : arr) {
        std::cin >> p.first;
        p.second = i++;
    }

    std::sort(std::begin(arr), std::end(arr));

    std::size_t left {};
    std::size_t right { std::size(arr) - 1 };

    while (left < right) {
        const auto sum = arr[left].first + arr[right].first;
        if (sum == x) {
            std::cout << arr[left].second + 1 << ' ' << arr[right].second + 1 << '\n';
            return 0;
        } else if (sum < x) {
            ++left;
        } else {
            --right;
        }
    }
    std::cout << "IMPOSSIBLE\n";
}

void solve() {}
