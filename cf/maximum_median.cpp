#include <bits/stdc++.h>

using ll = long long;
#define all(x) std::begin((x)), std::end((x))
#define sci(x) static_cast<int>((x))

void open_file(std::string name, bool usaco = true) {
    freopen((name + (usaco ? ".in" : "")).c_str(), "r", stdin);
    freopen((name + (usaco ? ".out" : "")).c_str(), "w", stdout);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    long long N {}, N_ops {};
    std::cin >> N >> N_ops;

    std::vector<long long> arr(N);
    std::ranges::for_each(arr, [](auto& a) { std::cin >> a; });
    std::ranges::sort(arr);

    const long long mid = N / 2;

    for (long long i { mid }; i < N; ++i) {
        const long long count = i - mid + 1;
        /* Consider raising */
        if (i + 1 < N) {
            const long long cost = count * (arr[i + 1] - arr[i]);
            if (cost <= N_ops) {
                N_ops -= cost;
                continue;
            }
        }
        /* We get here if we did not continue -> not enough ops */
        /* Distribute the rest of the operations among the count equally */
        std::cout << arr[i] + N_ops / count << '\n';
        return EXIT_SUCCESS;
    }
}
