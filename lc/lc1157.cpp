#include <bits/stdc++.h>

class MajorityChecker {
public:
    MajorityChecker(std::vector<int>& arr) : arr(std::move(arr)) { std::ranges::sort(arr); }

    int query(int left, int right, int threshold) {}

private:
    std::vector<int> arr;
};

/**
 * Your MajorityChecker object will be instantiated and called as such:
 * MajorityChecker* obj = new MajorityChecker(arr);
 * int param_1 = obj->query(left,right,threshold);
 */
