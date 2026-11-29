/* Official Solution 1 */
// 并查集模板
class UnionFind {
public:
    vector<int> parent;
    vector<int> size;
    int n;
    // 当前连通分量数目
    int setCount;
    
public:
    UnionFind(int _n): n(_n), setCount(_n), parent(_n), size(_n, 1) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int findset(int x) {
        return parent[x] == x ? x : parent[x] = findset(parent[x]);
    }
    
    bool unite(int x, int y) {
        x = findset(x);
        y = findset(y);
        if (x == y) {
            return false;
        }
        if (size[x] < size[y]) {
            swap(x, y);
        }
        parent[y] = x;
        size[x] += size[y];
        --setCount;
        return true;
    }
    
    bool connected(int x, int y) {
        x = findset(x);
        y = findset(y);
        return x == y;
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        UnionFind uf(n);
        vector<bool> ans;
        for (const auto& req: requests) {
            int x = uf.findset(req[0]), y = uf.findset(req[1]);
            if (x != y) {
                bool check = true;
                for (const auto& res: restrictions) {
                    int u = uf.findset(res[0]), v = uf.findset(res[1]);
                    if ((x == u && y == v) || (x == v && y == u)) {
                        check = false;
                        break;
                    }
                }
                if (check) {
                    ans.push_back(true);
                    uf.unite(x, y);
                }
                else {
                    ans.push_back(false);
                }
            }
            else {
                ans.push_back(true);
            }
        }
        return ans;
    }
};


/* Official Solution 2 */
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        // 初始化并查集
        vector<int> fa(n);
        ranges::iota(fa, 0); // fa[i] = i

        auto find = [&](this auto&& find, int x) -> int {
            if (fa[x] != x) {
                fa[x] = find(fa[x]);
            }
            return fa[x];
        };

        vector<bool> ans(requests.size());
        for (int i = 0; i < requests.size(); i++) {
            int u = find(requests[i][0]);
            int v = find(requests[i][1]);
            // 暴力检查
            bool ok = true;
            for (auto& r : restrictions) {
                int x = find(r[0]);
                int y = find(r[1]);
                if (x == u && y == v || x == v && y == u) {
                    ok = false;
                    break; // 不能连边
                }
            }
            if (ok) { // 可以连边
                fa[u] = v; // 并查集合并
                ans[i] = true;
            }
        }
        return ans;
    }
};


/* Official Solution 3 */
class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        // 初始化并查集
        vector<int> fa(n);
        ranges::iota(fa, 0); // fa[i] = i;
        vector<int> size(n, 1);

        auto find = [&](this auto&& find, int x) -> int {
            if (fa[x] != x) {
                fa[x] = find(fa[x]);
            }
            return fa[x];
        };

        // ban[i][x] 表示代表元为 i 的连通块不能与代表元为 x 的连通块合并
        vector<unordered_set<int>> ban(n);
        // 初始化无法合并的连通块
        for (auto& r : restrictions) {
            int x = r[0], y = r[1];
            ban[x].insert(y);
            ban[y].insert(x);
        }

        vector<bool> ans(requests.size());
        for (int i = 0; i < requests.size(); i++) {
            // 把代表元为 u 的连通块与代表元为 v 的连通块合并
            int u = find(requests[i][0]);
            int v = find(requests[i][1]);
            if (u == v) { // 已经合并
                ans[i] = true;
                continue;
            }
            if (ban[u].contains(v)) { // 无法合并
                continue;
            }

            // 启发式合并：总是把小的连通块合并到大的连通块
            if (size[u] > size[v]) {
                swap(u, v);
            }

            // 把 u 并入 v，那么无法与 u 合并的连通块，也无法与 v 合并
            for (int x : ban[u]) {
                ban[v].insert(x);
                ban[x].erase(u); // 删掉旧的
                ban[x].insert(v); // 添加新的
            }
            ban[u].clear(); // 保证空间复杂度

            fa[u] = v; // 并查集合并
            size[v] += size[u];
            ans[i] = true;
        }
        return ans;
    }
};
