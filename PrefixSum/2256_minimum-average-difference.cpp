/* Original Solution 1 */
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        long long sum = reduce(nums.begin(), nums.end(), 0LL);
        long long preSum = 0LL;
        int n = nums.size();
        int minDiff = INT_MAX;
        int minId;

        for (int i = 0; i < n - 1; i++) {
            preSum += nums[i];
            int curDiff = abs(preSum / (i + 1) - (sum - preSum)/(n - i - 1));

            if (curDiff < minDiff) {
                minDiff = curDiff;
                minId = i;
            }
        }

        if (minDiff < sum / n) {
            return n - 1;
        }

        return minId;
    }
};


/* Official Solution 1 */
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size(), ans = 0;
        long long total = accumulate(nums.begin(), nums.end(), 0LL);
        long long prefix = 0, minDiff = LLONG_MAX;
        for (int i = 0; i < n; i++) {
            prefix += nums[i];
            long long left = prefix / (i + 1);
            long long right = i + 1 < n ? (total - prefix) / (n - i - 1) : 0;
            long long diff = abs(left - right);
            if (diff < minDiff) {
                minDiff = diff;
                ans = i;
            }
        }
        return ans;
    }
};
