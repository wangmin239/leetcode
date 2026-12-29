/* Official Solution 1 */
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> pre(n);
        for (const auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        vector<int> f(1 << n, -1);
        f[0] = 0;
        for (int s = 0; s < (1 << n); ++s) {
            if (f[s] == -1) {
                continue;
            }
            int pos = __builtin_popcount(s) + 1;
            for (int v = 0; v < n; ++v) {
                if ((s >> v & 1) || (s & pre[v]) != pre[v]) {
                    continue;
                }
                int t = s | (1 << v);
                f[t] = max(f[t], f[s] + pos * score[v]);
            }
        }
        return f.back();
    }
};

/* Official Solution 2 */
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        if (edges.empty()) {
            ranges::sort(score);
            int ans = 0;
            for (int i = 0; i < n; i++) {
                ans += score[i] * (i + 1);
            }
            return ans;
        }

        // 记录每个节点的先修课（直接前驱）
        vector<int> pre(n);
        for (auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        vector<int> memo(1 << n);
        auto dfs = [&](this auto&& dfs, int s) -> int {
            int& res = memo[s]; // 注意这里是引用
            if (res) { // 之前计算过
                return res;
            }
            int i = popcount((uint32_t) s); // 已学课程数
            // 枚举还没学过的课程 j，且 j 的所有先修课都学完了
            for (int j = 0; j < n; j++) {
                if ((s >> j & 1) == 0 && (s | pre[j]) == s) {
                    res = max(res, dfs(s | 1 << j) + score[j] * (i + 1));
                }
            }
            return res;
        };
        return dfs(0);
    }
};


/* Official Solution 3 */
class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        if (edges.empty()) {
            ranges::sort(score);
            int ans = 0;
            for (int i = 0; i < n; i++) {
                ans += score[i] * (i + 1);
            }
            return ans;
        }

        // 记录每个节点的先修课（直接前驱）
        vector<int> pre(n);
        for (auto& e : edges) {
            pre[e[1]] |= 1 << e[0];
        }

        uint32_t u = 1 << n;
        vector<int> f(u, -1);
        f[0] = 0;

        for (uint32_t s = 0; s < u - 1; s++) {
            if (f[s] < 0) { // 不合法状态，比如已经学完后面的课程，但前面的课程还没学
                continue;
            }
            int i = popcount(s); // 已学课程数
            // 枚举还没学过的课程 j，且 j 的所有先修课都学完了
            for (int j = 0; j < n; j++) {
                if ((s >> j & 1) == 0 && (s | pre[j]) == s) {
                    int new_s = s | 1 << j;
                    f[new_s] = max(f[new_s], f[s] + score[j] * (i + 1));
                }
            }
        }
        return f[u - 1];
    }
};
