#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}
std::vector<int> elements;
std::vector<int> permutation;

void solve() {
    if (elements.empty()) {
        for (auto num : permutation) {
            cout << num << ' ';
        }
        cout << '\n';
        std::exit(0);
    } else {
        for (int i = std::size(elements) - 1; i >= 0; --i) {
            const int num_at_i = elements[i];
            if (permutation.empty() || std::abs(num_at_i - permutation.back()) > 1) {
                elements.erase(std::begin(elements) + i);
                permutation.push_back(num_at_i);
                solve();
                permutation.pop_back();
                elements.insert(std::begin(elements) + i, num_at_i);
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N {};
    cin >> N;

    elements.resize(N);
    std::iota(std::rbegin(elements), std::rend(elements), 1);

    permutation.reserve(N);
    solve();
    std::cout << "NO SOLUTION\n";
}
