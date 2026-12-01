#include <algorithm>
#include <numeric>

class Solution {
private:
    long long lcm(long long x, long long y) {
        if (x == 0 || y == 0) return 0;
        return (x / std::gcd(x, y)) * y;
    }

    long long countUgly(long long x, long long a, long long b, long long c,
                        long long ab, long long bc, long long ac, long long abc) {
        long long total = (x / a) + (x / b) + (x / c);
        if (ab > 0) total -= x / ab;
        if (bc > 0) total -= x / bc;
        if (ac > 0) total -= x / ac;
        if (abc > 0) total += x / abc;
        return total;
    }

public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a, lb = b, lc = c;
        long long ab = lcm(la, lb);
        long long bc = lcm(lb, lc);
        long long ac = lcm(la, lc);
        long long abc = lcm(ab, lc);

        long long low = 1;
        long long high = 2000000000LL;

        while (low < high) {
            long long mid = low + (high - low) / 2;
            if (countUgly(mid, la, lb, lc, ab, bc, ac, abc) >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }
};