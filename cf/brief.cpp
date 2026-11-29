#include <bits/stdc++.h>
using namespace std;
struct Dim {
    int width {};
    int height {};
    char letter {};
};

void print_grid(array<Dim, 3> rects, int N, bool stacked) {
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
    Dim a { 5, 1, 'A' };
    Dim b { 5, 2, 'B' };
    Dim c { 5, 2, 'C' };
    print_grid({ a, b, c }, 5, true);
    a = { 6, 2, 'A' };
    b = { 4, 4, 'B' };
    c = { 4, 2, 'C' };
    print_grid({ a, b, c }, 6, false);
}
