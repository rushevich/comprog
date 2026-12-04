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
    long long target {};
    std::cin >> N >> target;

    std::vector<std::pair<long long, std::size_t>> arr(N);

    for (std::size_t i {}; i < N; ++i) {
        auto* const p = arr.data() + i;
        std::cin >> p->first;
        p->second = i;
    }

    std::sort(std::begin(arr), std::end(arr));

    for (std::size_t start {}; start + 2 < N; ++start) {
        std::size_t left { start + 1 }, right { N - 1 };
        while (left < right) {
            const auto sum = arr[start].first + arr[left].first + arr[right].first;
            if (sum == target) {
                std::cout << arr[start].second + 1 << ' ' << arr[left].second + 1 << ' '
                          << arr[right].second + 1 << '\n';
                return 0;
            } else if (sum < target) {
                left++;
            } else {
                --right;
            }
        }
    }
    std::cout << "IMPOSSIBLE\n";
}

void solve() {}
