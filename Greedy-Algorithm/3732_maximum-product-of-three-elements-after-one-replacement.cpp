/* Original Solution 1 */
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long multi = 1LL;
        int n = nums.size();
        auto comp = [](const int a, const int b) {
            return abs(a) > abs(b);
        };
        
        sort(nums.begin(), nums.end(), comp);

        return 1LL * abs(nums[0]) * abs(nums[1]) * 100000;
    }
};


/* Official Solution 1 */
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long mx = 0;
        long long mx2 = 0;
        for (int x : nums) {
            long long v = abs(x);
            if (v > mx) {
                mx2 = mx;
                mx = v;
            } else if (v > mx2) {
                mx2 = v;
            }
        }
        return mx * mx2 * 100000LL;
    }
};
