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

static auto NAMES = [] {
    auto arr = vector<string> { "Bessie", "Buttercup", "Belinda", "Beatrice",
                                "Bella",  "Blue",      "Betsy",   "Sue" };
    sort(all(arr));
    return arr;
}();

static auto INDICES = [] {
    map<string, int> map;
    for (int i {}; i < size(NAMES); ++i) {
        map[NAMES[i]] = i;
    }
    return map;
}();

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    open_file("lineup", true);
    solve();
}

void solve() {
    int nC {};
    cin >> nC;
    map<int, vector<int>> neighbors_of;
    while (nC--) {
        string first, second, token;
        cin >> first >> token >> token >> token >> token >> second;
        const int first_i = INDICES[first];
        const int second_i = INDICES[second];
        neighbors_of[first_i].push_back(second_i);
        neighbors_of[second_i].push_back(first_i);
    }

    vector<string> ordering;
    vector<bool> placed(size(NAMES));
    for (int c {}; c < size(NAMES); ++c) {
        /* We only place cows that have neighbor count <= 1 because cows with 2 neighbors have to be
         * placed between 2 cows, whereas with 1 or less neighbors, we can simply place them */
        if (!placed[c] && size(neighbors_of[c]) <= 1) {
            ordering.push_back(NAMES[c]);
            placed[c] = true;

            if (size(neighbors_of[c]) == 0)
                continue;

            int prev { c };
            int next { neighbors_of[c][0] };
            while (size(neighbors_of[next]) == 2) {
                ordering.push_back(NAMES[next]);
                placed[next] = true;

                int temp = next;
                next
                    = neighbors_of[next][0] == prev ? neighbors_of[next][1] : neighbors_of[next][0];
                prev = temp;
            }
            ordering.push_back(NAMES[next]);
            placed[next] = true;
        }
    }
    for (const auto& cow : ordering) {
        std::cout << cow << '\n';
    }
}
