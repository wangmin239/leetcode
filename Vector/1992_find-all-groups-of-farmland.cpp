/* Original Solution 1 */
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int rows = land.size();
        int cols = land.front().size();
        vector<vector<int>> groups;
        auto fillMatrix = [&land](int x0, int y0, int x1, int y1) {
            while (x0 <= x1) {
                for (int j = y0; j <= y1; j++) {
                    land[x0][j] = 2;
                }
                ++x0;
            }
        };

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                 if (land[i][j] == 1) {
                     int y = j + 1;
                     while (y < cols && land[i][y] == 1) {
                         ++y;
                     }

                     int x = i + 1;
                     while (x < rows && land[x][j] == 1) {
                         ++x;
                     }

                     groups.push_back({i, j, x - 1, y - 1});
                     fillMatrix(i, j, x - 1, y - 1);
                 }
            }
        }

        return groups;
    }
};



/* Official Solution 1 */
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size(), n = land[0].size();
        vector<vector<int>> ans;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (land[i][j] == 0 || (i > 0 && land[i - 1][j] == 1) ||
                    (j > 0 && land[i][j - 1] == 1)) {
                    continue;
                }
                int r = i, c = j;
                while (r + 1 < m && land[r + 1][j] == 1) {
                    r++;
                }
                while (c + 1 < n && land[i][c + 1] == 1) {
                    c++;
                }
                ans.push_back({i, j, r, c});
            }
        }
        return ans;
    }
};
