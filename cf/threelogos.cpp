#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

struct Dim {
    int w {};
    int h {};
    char l {};
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::array<Dim, 3> logos {};

    std::for_each(begin(logos), end(logos), [letter = 'A'](auto& dim) mutable {
        auto& [w, h, l] = dim;
        std::cin >> w >> h;
        if (w < h) {
            std::swap(w, h);
        }
        l = letter++;
    });

    std::sort(begin(logos), end(logos),
              [](const auto& a, const auto& b) { return std::max(a.w, a.h) > std::max(b.w, b.h); });
    const int board_W = logos.front().w;
    const int remaining_H = board_W - logos.front().h;

    /* 0 -> not valid, 1 -> stacked, 2 -> alongside */
    const auto valid_orientation = [board_W, remaining_H](const Dim& l1, const Dim& l2) -> int {
        /* Stack them */
        if (l1.w == board_W && l2.w == board_W && l1.h + l2.h == remaining_H) {
            return 1;
        }
        if (l1.h == remaining_H && l2.h == remaining_H && l1.w + l2.w == board_W) {
            return 2;
        }
        return 0;
    };

    const auto print_logos
        = [board_W, remaining_H](const Dim& top, const Dim& l1, const Dim& l2, int orientation) {
              for (int r {}; r < top.h; ++r) {
                  for (int c {}; c < board_W; ++c) {
                      std::cout << top.l;
                  }
                  std::cout << '\n';
              }
              /* stacked case */
              if (orientation == 1) {
                  for (int r {}; r < l1.h; ++r) {
                      for (int c {}; c < board_W; ++c) {
                          std::cout << l1.l;
                      }
                      std::cout << '\n';
                  }
                  for (int r {}; r < l2.h; ++r) {
                      for (int c {}; c < board_W; ++c) {
                          std::cout << l2.l;
                      }
                      std::cout << '\n';
                  }
              } else {
                  for (int r {}; r < remaining_H; ++r) {
                      for (int c {}; c < board_W; ++c) {
                          if (c >= l1.w) {
                              std::cout << l2.l;
                          } else {
                              std::cout << l1.l;
                          }
                      }
                      std::cout << '\n';
                  }
              }
          };

    for (int bm {}; bm < (1 << 2); ++bm) {

        auto l1 = logos[1];
        auto l2 = logos[2];
        if (bm & 1) {
            std::swap(l1.w, l1.h);
        }
        if (bm & (1 << 1)) {
            std::swap(l2.w, l2.h);
        }
        const auto validity = valid_orientation(l1, l2);
        if (validity) {
            std::cout << board_W << '\n';
            print_logos(logos[0], l1, l2, validity);
            return 0;
        }
    }

    std::cout << -1 << '\n';
    return 0;
}
