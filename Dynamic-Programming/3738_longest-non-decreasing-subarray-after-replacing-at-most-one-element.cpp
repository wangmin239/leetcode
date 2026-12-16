/* Official Solution 1 */
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int ans = 1, pre = 0;
        int l = 0;
        while (l < n) {
            int r = l;
            while (r + 1 < n && nums[r] <= nums[r + 1]) {
                ++r;
            }
            int len = r - l + 1;
            ans = max(ans, min(n, len + 1));
            if (l > 0 && (pre == 1 || len == 1 || nums[l - 2] <= nums[l] || nums[l - 1] <= nums[l + 1])) {
                ans = max(ans, pre + len);
            }
            pre = len;
            l = r + 1;
        }
        return ans;
    }
};

/* Official Solution 2 */
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<array<int, 2>> f(n);
        f[0] = {1, 1};

        int ans = 1; // 以 nums[0] 结尾的子数组长度
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] <= nums[i]) {
                f[i][0] = f[i - 1][0] + 1;
                f[i][1] = f[i - 1][1] + 1;
            } else {
                f[i][0] = 1;
                // 不需要写 f[i][1] = 1，因为下面算出来的值至少是 2
            }

            if (i >= 2 && nums[i - 2] <= nums[i]) {
                f[i][1] = max(f[i][1], f[i - 2][0] + 2);
            } else {
                f[i][1] = max(f[i][1], 2);
            }

            // ans = max({ans, f[i - 1][0] + 1, f[i][1]}); 这种写法比下面的慢
            ans = max(ans, max(f[i - 1][0] + 1, f[i][1]));
        }
        return ans;
    }
};

/* Official Solution 3 */
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return 1;
        }

        vector<int> suf(n);
        suf[n - 1] = 1;
        int ans = 2;
        for (int i = n - 2; i > 0; i--) {
            if (nums[i] <= nums[i + 1]) {
                suf[i] = suf[i + 1] + 1;
                ans = max(ans, suf[i] + 1); // 把 nums[i-1] 拼在 suf[i] 前面
            } else {
                suf[i] = 1;
            }
        }

        int pre = 1;
        for (int i = 1; i < n - 1; i++) {
            if (nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, pre + 1 + suf[i + 1]); // 替换 nums[i]
            }
            if (nums[i - 1] <= nums[i]) {
                pre++;
                ans = max(ans, pre + 1); // 把 nums[i+1] 拼在 pre 后面
            } else {
                pre = 1;
            }
        }
        return ans;
    }
};


/* Official Solution 4 */
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int pre0 = 0, f0 = 1, f1 = 1;

        int ans = 1; // 以 nums[0] 结尾的子数组长度
        for (int i = 1; i < nums.size(); i++) {
            int tmp = f0;
            if (nums[i - 1] <= nums[i]) {
                f0++;
                f1++;
            } else {
                f0 = 1;
                f1 = 0; // 清除旧数据
            }

            if (i >= 2 && nums[i - 2] <= nums[i]) {
                f1 = max(f1, pre0 + 2);
            } else {
                f1 = max(f1, 2);
            }

            ans = max(ans, max(tmp + 1, f1));
            pre0 = tmp;
        }
        return ans;
    }
};
