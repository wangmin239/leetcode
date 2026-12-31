/* Original Solution 1 */
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        auto& firstEdges = edges.front();
        auto& lastEdges = edges.back();

        if (firstEdges.front() == lastEdges.front() || firstEdges.front() == lastEdges.back()) {
            return firstEdges.front();
        }

        return firstEdges.back();
    }
};

/* Official Solution 1 */
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        int n = edges.size() + 1;
        vector<int> degrees(n + 1);
        for (auto & edge : edges) {
            degrees[edge[0]]++;
            degrees[edge[1]]++;
        }
        for (int i = 1; ; i++) {
            if (degrees[i] == n - 1) {
                return i;
            }
        }
    }
};


/* Official Solution 2 */
class Solution {
public:
    int findCenter(vector<vector<int>>& edges) {
        return edges[0][0] == edges[1][0] || edges[0][0] == edges[1][1] ? edges[0][0] : edges[0][1];
    }
};
