/* Original Solution 1 */
// 并查集模板
class UnionFind {
public:
    vector<int> parent;
    vector<unordered_set<int>> seq;

public:
    UnionFind(int n): parent(n), seq(n) {
        iota(parent.begin(), parent.end(), 0);
    }

    int findParent(int x) {
        return parent[x] == x ? x : parent[x] = findParent(parent[x]);
    }

    void unite(int x, int y) {
        x = findParent(x);
        y = findParent(y);
        if (x == y) {
            return ;
        }


        if (seq[x].size() < seq[y].size()) {
            swap(x, y);
        }
        parent[y] = x;

        seq[x].merge(seq[y]);
        seq[x].insert(y);
        seq[y].clear();
        return ;
    }

};
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        UnionFind uf(n);
        vector<unordered_set<int>> seq(n);

        for (const auto& ele : pairs) {
            uf.unite(ele.front(), ele.back());
        }

        for (int id = 0; id < n; id++) {
            auto& idSet = uf.seq[id];
            int size = idSet.size();

            if (size == 0) {
                continue;
            }

            string str(size + 1, s[id]);
            vector<int> ids(size + 1);
            int i = 1;

            ids[0] = id;
            for (int index : idSet) {
                str[i] = s[index];
                ids[i++] = index;
            }
            sort(str.begin(), str.end());
            sort(ids.begin(), ids.end());
            for (int i = 0; i < size + 1; i++) {
                int index = ids[i];
                s[index] = str[i];
            }
        }
        return s;
    }
};

/* Official Solution 1 */
class DisjointSetUnion {
private:
    vector<int> f, rank;
    int n;

public:
    DisjointSetUnion(int _n) {
        n = _n;
        rank.resize(n, 1);
        f.resize(n);
        for (int i = 0; i < n; i++) {
            f[i] = i;
        }
    }

    int find(int x) {
        return f[x] == x ? x : f[x] = find(f[x]);
    }

    void unionSet(int x, int y) {
        int fx = find(x), fy = find(y);
        if (fx == fy) {
            return;
        }
        if (rank[fx] < rank[fy]) {
            swap(fx, fy);
        }
        rank[fx] += rank[fy];
        f[fy] = fx;
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        DisjointSetUnion dsu(s.length());
        for (auto& it : pairs) {
            dsu.unionSet(it[0], it[1]);
        }
        unordered_map<int, vector<int>> mp;
        for (int i = 0; i < s.length(); i++) {
            mp[dsu.find(i)].emplace_back(s[i]);
        }
        for (auto& [x, vec] : mp) {
            sort(vec.begin(), vec.end(), greater<int>());
        }
        for (int i = 0; i < s.length(); i++) {
            int x = dsu.find(i);
            s[i] = mp[x].back();
            mp[x].pop_back();
        }
        return s;
    }
};


/* Official Solution 1 */
class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        // 初始化并查集
        vector<int> fa(n);
        ranges::iota(fa, 0); // fa[i] = i

        auto find = [&](this auto&& find, int x) -> int {
            if (fa[x] != x) {
                fa[x] = find(fa[x]);
            }
            return fa[x];
        };

        // 合并
        for (auto& p : pairs) {
            fa[find(p[0])] = find(p[1]);
        }

        // 把同一个连通块中的下标分到同一组
        vector<vector<int>> idx_groups(n);
        for (int i = 0; i < n; i++) { // i 从小到大，所以保存的下标已经有序，后面无需排序
            idx_groups[find(i)].push_back(i);
        }

        for (auto& idx : idx_groups) {
            string t;
            for (int i : idx) {
                t += s[i];
            }
            ranges::sort(t); // 字母从小到大排序

            // 小的字母填入小的下标，大的字母填入大的下标
            for (int i = 0; i < t.size(); i++) {
                s[idx[i]] = t[i];
            }
        }

        return s;
    }
};
