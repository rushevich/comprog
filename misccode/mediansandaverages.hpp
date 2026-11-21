#pragma once

#include <bits/stdc++.h>
#include <cassert>

template <int Min, int Max> class DataDescriber {
    static_assert(Max > Min);

public:
    DataDescriber() = default;

    void update(int val) {
        assert(val >= Min && val <= Max);
        ++data_[val - Min];
        sum_ += val;
        ++count_;
    }

    double mean() { return static_cast<double>(sum_) / count_; }

    /* odd: 1 2 3 4 5 , count = 5, / 2 = 2 , -> med = 3 */
    /* even: 1 2 3 4 5 6, ks to retrieve = 6 / 2 = 3 and 6/2 - 1 = 2 */
    double median() {
        assert(count_ > 0);
        const int count_h = count_ / 2;
        if (count_ % 2 == 0) {
            return static_cast<double>(kth_element(count_h) + kth_element(count_h - 1)) / 2.0;
        } else {
            return kth_element(count_h);
        }
    }

private:
    std::array<int, Max - Min + 1> data_ {};
    int count_ {}; /* number of data points */
    int sum_ {};

    /* Retrieves the kth element of all the data */
    int kth_element(int k) {
        assert(k >= 0 && k <= count_);
        int cur_count {};
        for (int i {}; i < size(data_); ++i) {
            const auto& freq = data_[i];
            cur_count += freq;
            if (cur_count >= k) {
                return i + Min;
            }
        }
        std::unreachable();
    }
};
