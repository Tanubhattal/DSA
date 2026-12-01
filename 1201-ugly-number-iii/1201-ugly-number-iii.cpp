#include <algorithm>
#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long x = a, y = b, z = c;
        long long ab = std::lcm(x, y);
        long long bc = std::lcm(y, z);
        long long ac = std::lcm(x, z);
        long long abc = std::lcm(ab, z);

        long long lo = 1, hi = 2000000000LL, ans = hi;
        while (lo <= hi) {
            long long mid = lo + (hi - lo) / 2;
            long long count = (mid / x) + (mid / y) + (mid / z)
                            - (mid / ab) - (mid / bc) - (mid / ac)
                            + (mid / abc);
            if (count >= n) {
                ans = mid;
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return static_cast<int>(ans);
    }
};