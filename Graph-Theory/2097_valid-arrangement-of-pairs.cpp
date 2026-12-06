/* Official Solution 1 */
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // 存储图
        unordered_map<int, vector<int>> edges;
        // 存储入度和出度
        unordered_map<int, int> indeg, outdeg;
        for (const auto& p: pairs) {
            int x = p[0], y = p[1];
            edges[x].push_back(y);
            ++indeg[y];
            ++outdeg[x];
        }
        
        // 寻找起始节点
        int start = pairs[0][0];
        for (const auto& [x, occ]: outdeg) {
            // 如果有节点出度比入度恰好多 1，那么只有它才能是起始节点
            if (occ == indeg[x] + 1) {
                start = x;
                break;
            }
        }
        
        vector<vector<int>> ans;
        
        // 深度优先搜索（Hierholzer 算法）求解欧拉通路
        function<void(int)> dfs = [&](int u) {
            while (!edges[u].empty()) {
                int v = edges[u].back();
                edges[u].pop_back();
                dfs(v);
                ans.push_back({u, v});
            }
        };
        
        dfs(start);
        reverse(ans.begin(), ans.end());
        return ans;
    }
};

/* Official Solution 2 */
class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<pair<int, int>>> g;
        unordered_map<int, int> in_deg;
        for (int i = 0; i < pairs.size(); i++) {
            int x = pairs[i][0], y = pairs[i][1];
            g[x].emplace_back(y, i); // 建有向图
            in_deg[y]++; // 统计入度
        }

        int start = 0;
        for (auto& [i, to] : g) {
            if (to.size() == in_deg[i] + 1) { // 半欧拉图：把出度比入度大 1 的点作为起点
                start = i;
                break;
            }
            start = i; // 欧拉图：随便找一个点作为起点
        }

        vector<vector<int>> ans;

        auto dfs = [&](this auto&& dfs, int x) -> void {
            while (!g[x].empty()) {
                auto [y, i] = g[x].back();
                g[x].pop_back();
                dfs(y);
                ans.push_back(pairs[i]); // 记录欧拉路径
            }
        };

        dfs(start);
        ranges::reverse(ans);
        return ans;
    }
};
