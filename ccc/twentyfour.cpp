#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define all(x) begin((x)), end((x))
#define sci(x) static_cast<int>((x))

void open_file(string name, bool usaco = false) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int do_op(int a, int b, int op) {
    if (a == INT_MIN || b == INT_MIN)
        return INT_MIN;
    switch (op) {
    case 0:
        return a + b;
    case 1:
        return a - b;
    case 2:
        return a * b;
    case 3:
        return (b != 0 && a % b == 0) ? a / b : INT_MIN;
    default:
        throw std::logic_error("bad op.");
    }
}

void solve() {
    std::array<int, 4> hand {};
    for (auto& card : hand) {
        std::cin >> card;
    }

    std::vector<int> perm;
    std::vector<int> used(4, 0);
    perm.reserve(4);
    int max_val {};
    auto find_max_val = [&perm, &hand, &used, &max_val](this auto& self) -> void {
        if (std::size(perm) == 4) {
            for (int op1 {}; op1 < 4; ++op1) {
                for (int op2 {}; op2 < 4; ++op2) {
                    for (int op3 {}; op3 < 4; ++op3) {
                        int left_val = do_op(perm[0], perm[1], op1);
                        int right_val = do_op(perm[2], perm[3], op2);
                        int total = do_op(left_val, right_val, op3);
                        if (total != INT_MIN && total <= 24) {
                            max_val = std::max(max_val, total);
                        }
                        left_val = do_op(perm[0], perm[1], op1);
                        right_val = do_op(left_val, perm[2], op2);
                        total = do_op(right_val, perm[3], op3);
                        if (total != INT_MIN && total <= 24) {
                            max_val = std::max(max_val, total);
                        }
                    }
                }
            }
        } else {
            for (size_t i {}; i < 4; ++i) {
                if (used[i])
                    continue;
                perm.push_back(hand[i]);
                used[i] = 1;
                self();
                used[i] = 0;
                perm.pop_back();
            }
        }
    };
    find_max_val();
    cout << max_val << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nHands {};
    cin >> nHands;

    while (nHands--) {
        solve();
    }
}
