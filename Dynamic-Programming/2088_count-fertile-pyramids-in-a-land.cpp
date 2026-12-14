/* Official Solution 1 */
class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> f(m, vector<int>(n));
        int ans = 0;
        // 金字塔
        for (int i = m - 1; i >= 0; --i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) {
                    f[i][j] = -1;
                }
                else if (i == m - 1 || j == 0 || j == n - 1) {
                    f[i][j] = 0;
                }
                else {
                    f[i][j] = min({f[i + 1][j - 1], f[i + 1][j], f[i + 1][j + 1]}) + 1;
                    ans += f[i][j];
                }
            }
        }
        // 倒金字塔
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) {
                    f[i][j] = -1;
                }
                else if (i == 0 || j == 0 || j == n - 1) {
                    f[i][j] = 0;
                }
                else {
                    f[i][j] = min({f[i - 1][j - 1], f[i - 1][j], f[i - 1][j + 1]}) + 1;
                    ans += f[i][j];
                }
            }
        }
        
        return ans;
    }
};



/* Official Solution 2 */
class Solution {
    int solve(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        vector memo(m, vector<int>(n));

        auto dfs = [&](this auto&& dfs, int i, int j) -> int {
            if (i == m || j < 0 || j == n || grid[i][j] == 0) {
                return 0;
            }
            int& res = memo[i][j]; // 注意这里是引用
            if (res == 0) { // 之前没有计算过
                res = min({dfs(i + 1, j - 1), dfs(i + 1, j), dfs(i + 1, j + 1)}) + 1;
            }
            return res;
        };

        int ans = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                ans += max(dfs(i, j) - 1, 0);
            }
        }
        return ans;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = solve(grid); // 正金字塔的个数
        ranges::reverse(grid);
        ans += solve(grid); // 倒金字塔的个数
        return ans;
    }
};


/* Official Solution 3 */
class Solution {
    int solve(vector<vector<int>>& grid) {
        int n = grid[0].size();
        vector<int> f(n + 2);
        int ans = 0;
        for (auto& row : grid) {
            int pre = 0; // 上一排的 f[j]
            for (int j = 0; j < n; j++) {
                if (row[j]) {
                    int tmp = f[j + 1];
                    f[j + 1] = min(min(pre, f[j + 1]), f[j + 2]) + 1; // 这样写比 min({...}) 快
                    ans += f[j + 1] - 1;
                    pre = tmp;
                } else {
                    pre = f[j + 1];
                    f[j + 1] = 0;
                }
            }
        }
        return ans;
    }

public:
    int countPyramids(vector<vector<int>>& grid) {
        int ans = solve(grid); // 倒金字塔的个数
        ranges::reverse(grid);
        ans += solve(grid); // 正金字塔的个数
        return ans;
    }
};
