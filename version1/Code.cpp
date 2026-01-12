// Code.cpp
#include "Code.h"
#include <vector>
#include <algorithm>
using namespace std;

int testFunction(const vector<int>& vec, int target) {
    // Constant-time dummy overhead
    // volatile int sink = 0;
    // for (int i = 0; i < 10000; ++i)
    //     sink += i;

    // O(log n)
    // int l = 0, r = vec.size() - 1;
    // while (l <= r) {
    //     int m = l + (r - l) / 2;
    //     if (vec[m] == target) break;
    //     else if (vec[m] < target) l = m + 1;
    //     else r = m - 1;
    // }

    // O(n)
    // for (int j = 0; j < vec.size(); ++j)
    //     if (vec[j] == target)
    //         break;

    // O(n log n)
    // vector<int> copy = vec;
    // sort(copy.begin(), copy.end());

    // O(n^2)
    // for (int a = 0; a < vec.size(); ++a)
    //     for (int b = 0; b < vec.size(); ++b)
    //         if (a == b && vec[a] == target)
    //             break;

    // O(2^n)
    // function<void(int)> exponentialRecursion = [&](int depth) {
    //     if (depth == 0) return;
    //     exponentialRecursion(depth - 1);
    //     exponentialRecursion(depth - 1);
    // };
    // exponentialRecursion(vec.size());

    return 0;
}