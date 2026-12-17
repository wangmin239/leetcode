/* Original Solution 1 */
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> suffix(n, 2);
        int maxLen = 2;
        int preSum = 2;
        int prev = 1;

        suffix[n - 1] = 1;

        for (int i = n - 2; i > 0; i--) {
            if (nums[i] - nums[i + 1] == nums[i - 1] - nums[i]) {
                suffix[i - 1] = suffix[i] + 1;
            }
            maxLen = max(maxLen, suffix[i - 1]);
        }

        for (int i = 1; i < n - 1; i++) {
            if (nums[i] - nums[i - 1] == nums[i + 1] - nums[i]) {
                prev = preSum++;
                maxLen = max(maxLen, preSum);
                continue;
            }

            if (i + 2 < n && (nums[i + 2] - nums[i] == 2 * (nums[i] - nums[i - 1]))) {
                if (i + 3 < n && nums[i] - nums[i - 1] == nums[i + 3] - nums[i + 2]) {
                    maxLen = max(maxLen, preSum + suffix[i + 2] + 1);
                } else {
                    maxLen = max(maxLen, preSum + 2);
                }
            }

            if (i + 2 < n && (nums[i + 1] - nums[i - 1] == 2 * (nums[i + 2] - nums[i + 1]))) {
                if (i > 1 && nums[i - 1] - nums[i - 2] != nums[i + 2] - nums[i + 1]) {
                    prev = 1;
                }
                maxLen = max(maxLen, prev + suffix[i + 1] + 1);
            }

            maxLen = max(maxLen, preSum + 1);
            maxLen = max(maxLen, suffix[i] + 1);
            prev = preSum;
            preSum = 2;

        }

        return maxLen;
    }
};


/* Official Solution 1 */
class Solution {
    vector<int> calc(vector<int>& nums) {
        int n = nums.size();
        vector<int> pre(n);
        pre[0] = 1;
        pre[1] = 2;
        for (int i = 2; i < n; i++) {
            if (nums[i - 2] + nums[i] == nums[i - 1] * 2) { // 三个数等差
                pre[i] = pre[i - 1] + 1;
            } else {
                pre[i] = 2;
            }
        }
        return pre;
    }

public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        vector<int> pre = calc(nums);
        int ans = ranges::max(pre) + 1;
        if (ans >= n) { // 整个数组是等差的，或者修改端点元素后是等差的
            return n;
        }

        ranges::reverse(nums);
        vector<int> suf = calc(nums);
        ranges::reverse(suf);
        ranges::reverse(nums);
        // 注意 max(pre) == max(suf)，无需重复计算

        for (int i = 1; i < n - 1; i++) {
            // 把 nums[i] 改成 d2 / 2
            int d2 = nums[i + 1] - nums[i - 1];
            if (d2 % 2) { // d2 / 2 必须是整数
                continue;
            }

            bool ok_left = i > 1 && nums[i - 1] - nums[i - 2] == d2 / 2;
            bool ok_right = i + 2 < n && nums[i + 2] - nums[i + 1] == d2 / 2;

            if (ok_left && ok_right) {
                ans = max(ans, pre[i - 1] + 1 + suf[i + 1]);
            } else if (ok_left) {
                ans = max(ans, pre[i - 1] + 2);
            } else if (ok_right) {
                ans = max(ans, suf[i + 1] + 2);
            }
        }

        return ans;
    }
};


/* Official Solution 2 */
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        int pre_start = 0;
        int pre_end = -3;
        int pre_d = 0;
        int ans = 0;

        for (int i = 1; i < n;) {
            int start = i - 1;
            int d = nums[i] - nums[i - 1];
            i++;
            while (i < n && nums[i] - nums[i - 1] == d) {
                i++;
            }

            if (pre_d == d && pre_end + 2 == start && nums[start] - nums[pre_end] == d * 2) {
                // [pre_start, start-2] 是等差子数组
                // [start, i-1] 是等差子数组
                // 改 nums[start-1]
                ans = max(ans, i - pre_start);
            } else if (start > 1 && nums[start] - nums[start - 2] == d * 2) {
                if (start > 2 && nums[start - 2] - nums[start - 3] == d) {
                    // 通过修改 nums[start-1]，和 nums[start-2] nums[start-3] 连起来，子数组长度多三
                    ans = max(ans, i - start + 3);
                } else {
                    // 通过修改 nums[start-1]，和 nums[start-2] 连起来，子数组长度多二
                    ans = max(ans, i - start + 2);
                }
            } else if (i < n - 1 && nums[i + 1] - nums[i - 1] == d * 2) {
                // 通过修改 nums[i]，和 nums[i+1] 连起来，子数组长度多二
                ans = max(ans, i - start + 2);
            } else {
                // 通过修改 nums[start-1] 或者 nums[i]，子数组长度多一（但不能超过 n）
                ans = max(ans, min(i - start + 1, n));
            }

            // 记录至少有三个数的等差子数组
            if (i - start > 2) {
                pre_start = start;
                pre_end = i - 1;
                pre_d = d;
            }
        }
        return ans;
    }
};


/* Official Solution 3 */
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int ans = 0;
        int i = 1, n = nums.size();
        while (true) {
            // 枚举 i-1 和 i 作为等差子数组的前两项，且我们不改 nums[i-1] 和 nums[i]
            int start = i - 1;
            int d = nums[i] - nums[i - 1];

            // 往右移动，直到 nums[i] 不满足等差
            i++;
            while (i < n && nums[i] - nums[i - 1] == d) {
                i++;
            }

            // 现在 [start, i-1] 是等差子数组
            // 要想让子数组更长，要么改 nums[start-1]，要么改 nums[i]

            // 改 nums[start-1]
            if (start >= 2 && nums[start] - nums[start - 2] == d * 2) { // 可以和 nums[start-2] 连起来
                ans = max(ans, i - start + 2); // 等差子数组 [start-2, i-1]
                // 继续往左延长的情况等同于上一段继续往右延长，无需重复计算
            } else { // 子数组左端点最远只能到 max(start-1,0)
                ans = max(ans, i - max(start - 1, 0)); // 等差子数组 [max(start-1,0), i-1]
            }

            if (i == n) {
                return ans;
            }

            // 改 nums[i]
            if (i < n - 1 && nums[i + 1] - nums[i - 1] == d * 2) { // 可以和 nums[i+1] 连起来
                // 继续往右延长
                int j = i + 2;
                while (j < n && nums[j] - nums[j - 1] == d) {
                    j++;
                }
                ans = max(ans, j - start); // 等差子数组 [start, j-1]
            } else { // 子数组右端点最远只能到 i
                ans = max(ans, i - start + 1); // 等差子数组 [start, i]
            }
        }
    }
};

/* Official Solution 4 */
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;

        // memo[i][j] 初始化为 -1，表示未计算
        vector<array<int, 4>> memo(n);
        for (auto& a : memo) a.fill(-1);

        auto dfs = [&](auto&& self, int i, int j) -> int {
            if (i <= 1) {
                return i + 1; // 等差子数组 [0, i]，长为 i+1
            }

            int& res = memo[i][j];
            if (res != -1) {
                return res;
            }

            res = 2; // 等差子数组 [i-1, i]，长为 2

            if (j == 0) { // 没有发生替换
                if ((long long)nums[i - 2] + nums[i] == (long long)nums[i - 1] * 2) {
                    res = self(self, i - 1, 0) + 1;
                }
            } else if (j == 1) { // 替换位置 <= i-2
                res = 3; // 替换 nums[i-2]
                long long d = (long long)nums[i] - nums[i - 1];

                if (i >= 3 && (long long)nums[i - 1] - nums[i - 3] == d * 2) {
                    res = self(self, i - 1, 3) + 1; // 替换 nums[i-2]
                }
                if ((long long)nums[i - 1] - nums[i - 2] == d) {
                    res = max(res, self(self, i - 1, 1) + 1); // 替换位置 <= i-3
                }
            } else if (j == 2) { // 替换 nums[i]
                res = self(self, i - 1, 0) + 1;
            } else { // j == 3，替换 nums[i-1]
                long long diff = (long long)nums[i] - nums[i - 2];
                if (diff % 2 == 0) {
                    res = 3;
                    long long step = diff / 2;
                    if (i >= 3 && (long long)nums[i - 2] - nums[i - 3] == step) {
                        res = self(self, i - 2, 0) + 2;
                    }
                }
            }

            return res;
        };

        int ans = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < 4; ++j) {
                ans = max(ans, dfs(dfs, i, j));
            }
        }
        return ans;
    }
};


/* Official Solution 5 */
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        // pre[i][0]：长度，pre[i][1]：公差
        auto pre = make_unique<array<int, 2>[]>(n);
        auto suf = make_unique<array<int, 2>[]>(n);

        pre[0] = {1, 0};
        int ans = 1;

        for (int i = 1; i < n; i++) {
            int d = nums[i] - nums[i - 1];

            if (i > 1 && pre[i - 1][1] == d) {
                pre[i] = {pre[i - 1][0] + 1, d};
            } else {
                pre[i] = {2, d};
            }

            ans = max(ans, pre[i][0]);
        }

        if (ans == n) return n;

        ans++;

        suf[n - 1] = {1, 0};

        for (int i = n - 2; i >= 0; i--) {
            int d = nums[i + 1] - nums[i];

            if (i < n - 2 && suf[i + 1][1] == d) {
                suf[i] = {suf[i + 1][0] + 1, d};
            } else {
                suf[i] = {2, d};
            }
        }

        for (int i = 1; i < n - 1; i++) {
            int d = nums[i + 1] - nums[i - 1];

            if (d % 2 != 0) continue;

            int diff = d / 2;

            if (pre[i - 1][1] == diff) {
                ans = max(ans, pre[i - 1][0] + 2);
            }

            if (suf[i + 1][1] == diff) {
                ans = max(ans, suf[i + 1][0] + 2);
            }

            if (pre[i - 1][1] == diff && suf[i + 1][1] == diff) {
                ans = max(ans, pre[i - 1][0] + suf[i + 1][0] + 1);
            }
        }

        return ans;
    }
};



