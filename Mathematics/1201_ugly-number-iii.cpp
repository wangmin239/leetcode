/* Official Solution 1 */
class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        // 预处理四个最小公倍数，使得每次计算 f(x) 只需要 O(1) 时间
        long long lab = lcm((long long)a, (long long)b);
        long long lac = lcm((long long)a, (long long)c);
        long long lbc = lcm((long long)b, (long long)c);
        long long labc = lcm(lab, (long long)c);

        // 容斥原理：计算 [1, x] 中丑数的个数
        auto countUgly = [&](long long x) -> long long {
            return x / a + x / b + x / c - x / lab - x / lac - x / lbc + x / labc;
        };

        // 二分最小的满足 f(x) >= n 的 x，即为第 n 个丑数
        long long lo = 1, hi = 2000000000LL;
        while (lo < hi) {
            long long mid = lo + (hi - lo) / 2;
            if (countUgly(mid) >= n) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        }
        return (int)lo;
    }
};
