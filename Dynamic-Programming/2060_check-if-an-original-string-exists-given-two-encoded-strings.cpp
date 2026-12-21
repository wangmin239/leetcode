/* Official Solution 1 */
class Solution {
private:
    int f[41][41][2][1000];

public:
    bool possiblyEquals(string s1, string s2) {
        memset(f, -1, sizeof(f));
        int m = s1.size(), n = s2.size();

        function<bool(int, int, int, int)> dfs = [&](int i, int j, int which, int rest) -> bool {
            // 记忆化
            if (f[i][j][which][rest] != -1) {
                return f[i][j][which][rest];
            }

            if (which == 0) {
                if (j == n) {
                    return f[i][j][which][rest] = (i == m && !rest);
                }
                else if (isalpha(s2[j])) {
                    if (!rest && i != m && isalpha(s1[i])) {
                        return f[i][j][which][rest] = (s1[i] == s2[j] ? dfs(i + 1, j + 1, 0, 0) : false);
                    }
                    else {
                        return f[i][j][which][rest] = (rest >= 1 ? dfs(i, j + 1, 0, rest - 1) : dfs(i, j + 1, 1, 1));
                    }
                }
                else {
                    int x = 0, k = j;
                    while (k < n && isdigit(s2[k])) {
                        x = x * 10 + (s2[k] - '0');
                        if ((rest >= x && dfs(i, k + 1, 0, rest - x)) || (rest < x && dfs(i, k + 1, 1, x - rest))) {
                            return f[i][j][which][rest] = true;
                        }
                        ++k;
                    }
                    return f[i][j][which][rest] = false;
                }
            }
            else {
                if (i == m) {
                    return f[i][j][which][rest] = (j == n && !rest);
                }
                else if (isalpha(s1[i])) {
                    if (!rest && j != n && isalpha(s2[j])) {
                        return f[i][j][which][rest] = (s1[i] == s2[j] ? dfs(i + 1, j + 1, 0, 0) : false);
                    }
                    else {
                        return f[i][j][which][rest] = (rest >= 1 ? dfs(i + 1, j, 1, rest - 1) : dfs(i + 1, j, 0, 1));
                    }
                }
                else {
                    int x = 0, k = i;
                    while (k < m && isdigit(s1[k])) {
                        x = x * 10 + (s1[k] - '0');
                        if ((rest >= x && dfs(k + 1, j, 1, rest - x)) || (rest < x && dfs(k + 1, j, 0, x - rest))) {
                            return f[i][j][which][rest] = true;
                        }
                        ++k;
                    }
                    return f[i][j][which][rest] = false;
                }
            }
        };

        return dfs(0, 0, 0, 0);
    }
};



/* Official Solution 2 */
class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        constexpr int BIAS = 999;
        int n = s1.size(), m = s2.size();
        vector vis(n + 1, vector<array<int8_t, BIAS * 2 + 1>>(m + 1));

        auto dfs = [&](this auto&& dfs, int i, int j, int d) -> bool {
            if (i == n && j == m) {
                return d == 0;
            }
            if (vis[i][j][d + BIAS]) {
                // 之前访问 (i,j,d) 的时候没有返回 true，那么重复递归也不会返回 true
                return false;
            }
            vis[i][j][d + BIAS] = true;

            // 展开 s1 的数字
            if (i < n && isdigit(s1[i])) {
                int x = 0;
                for (int k = i; k < n && isdigit(s1[k]); k++) {
                    x = x * 10 + s1[k] - '0';
                    if (dfs(k + 1, j, d + x)) {
                        return true;
                    }
                }
                return false; // 所有展开方式都无法匹配
            }

            // 展开 s2 的数字
            if (j < m && isdigit(s2[j])) {
                int x = 0;
                for (int k = j; k < m && isdigit(s2[k]); k++) {
                    x = x * 10 + s2[k] - '0';
                    if (dfs(i, k + 1, d - x)) {
                        return true;
                    }
                }
                return false; // 所有展开方式都无法匹配
            }

            // 现在 s1[i] 和 s2[j] 都是字母
            if (d < 0) { // s2 的一个问号与字母 s1[i] 匹配
                return i < n && dfs(i + 1, j, d + 1);
            }
            if (d > 0) { // s1 的一个问号与字母 s2[j] 匹配
                return j < m && dfs(i, j + 1, d - 1);
            }
            // 如果一个是字母另一个下标越界，或者两个字母不相等，那么匹配失败，否则继续匹配
            return i < n && j < m && s1[i] == s2[j] && dfs(i + 1, j + 1, 0);
        };

        return dfs(0, 0, 0);
    }
};
