#include <bits/stdc++.h>

class Solution {
public:
    long long maximizeAnd(std::vector<int>& nums, int k, int budget) {
        auto cost = [](uint64_t x, uint64_t target) -> uint64_t {
            uint64_t missing = target & ~x;
            if (missing == 0) {
                return 0;
            }

            int b {};
            while (missing != 0) {
                missing >>= 1;
                ++b;
            }
            --b;
            uint64_t low = (1 << (b + 1)) - 1;

            uint64_t y = (x & ~low) | (target & low);
            return y - x;
        };

        auto budget_distributable = [&nums, budget, k, &cost](int upto) {
            int current_budget = budget;
            for (size_t i {}; i < k; ++i) {
                const auto& num = nums[i];
                current_budget -= cost(num, upto);
                if (current_budget < 0) {
                    return false;
                }
            }
            return current_budget >= 0;
        };

        uint64_t current_target {};
        for (int i { 30 }; i >= 0; --i) {
            const uint64_t potential_target = current_target | (1 << i);
            std::nth_element(std::begin(nums), std::begin(nums) + k, std::end(nums),
                             [&cost, potential_target](int a, int b) {
                                 return cost(a, potential_target) < cost(b, potential_target);
                             });
            if (budget_distributable(potential_target)) {
                current_target = potential_target;
            }
        }
        return current_target;
    }
};
