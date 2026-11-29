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

struct Dim {
    int width {};
    int height {};
    char letter {};
};

void print_grid(array<Dim, 3> rects, int N, bool stacked) {
    cout << N << '\n';
    if (stacked) {
        for (const auto& r : rects) {
            for (int i {}; i < r.height; ++i) {
                for (int j {}; j < r.width; ++j) {
                    cout << r.letter;
                }
                cout << '\n';
            }
        }
    }

    else {
        const auto& [r1, r2, r3] = rects;

        for (int i {}; i < r1.height; ++i) {
            for (int j {}; j < r1.width; ++j) {
                cout << r1.letter;
            }
            cout << '\n';
        }

        const int rem_h = N - r1.height;
        for (int i {}; i < rem_h; ++i) {
            for (int j {}; j < N; ++j) {
                if (j < r2.width) {
                    cout << r2.letter;
                } else {
                    cout << r3.letter;
                }
            }
            cout << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    array<Dim, 3> logos {};
    for (char l { 'A' }; auto& log : logos) {
        cin >> log.width >> log.height;
        log.letter = l++;
    }

    sort(all(logos), [](const auto& a, const auto& b) {
        return max(a.width, a.height) > max(b.width, b.height);
    });
    Dim& top = logos.front();
    if (top.width < top.height)
        swap(top.width, top.height);
    const int side_l = top.width;
    int remaining_h = side_l - top.height;
    for (int i {}; i < 1 << 2; ++i) {
        int w1 { logos[1].width };
        int h1 { logos[1].height };
        int w2 { logos[2].width };
        int h2 { logos[2].height };
        if (i & 1) {
            swap(w1, h1);
        }
        if ((i >> 1) & 1) {
            swap(w2, h2);
        }
        /* side-by-side case */
        if (h1 == h2 && h1 == remaining_h) {
            if (w1 + w2 == side_l) {
                print_grid(
                    { top, Dim { w1, h1, logos[1].letter }, Dim { w2, h2, logos[2].letter } },
                    side_l, false);
                return 0;
            }
        }

        /* stacked case */
        if (w1 == w2 && w1 == side_l) {
            if (h1 + h2 == remaining_h) {
                print_grid(
                    { top, Dim { w1, h1, logos[1].letter }, Dim { w2, h2, logos[2].letter } },
                    side_l, true);
                return 0;
            }
        }
    }
    cout << -1 << '\n';
}

void solve() {}
