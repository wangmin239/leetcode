/* Original Solution 1 */
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        int m = operations.size();
        unordered_map<int, int> pos;

        for (int i = 0; i < n; i++) {
            pos[nums[i]] = i;
        }

        for (const auto& oper : operations) {
            int x = oper.front();
            int y = oper.back();

            int index = pos[x];
            pos.erase(x);
            pos[y] = index;
        }

        for (auto [num, index] : pos) {
            nums[index] = num;
        }

        return nums;
    }
};


/* Official Solution 1 */
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();
        unordered_map<int, int> pos;
        for (int i = 0; i < n; ++i) {
            pos[nums[i]] = i;
        }

        for (const auto& op: operations) {
            int x = op[0], y = op[1];
            int index = pos[x];
            nums[index] = y;
            pos.erase(x);
            pos[y] = index;
        }

        return nums;
    }
};


/* Official Solution 2 */
class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> trans;
        int m = operations.size();
        for (int i = m - 1; i >= 0; --i) {
            int x = operations[i][0], y = operations[i][1];
            trans[x] = trans.count(y) ? trans[y] : y;
        }

        for (int& x: nums) {
            if (trans.count(x)) {
                x = trans[x];
            }
        }
        return nums;
    }
};
