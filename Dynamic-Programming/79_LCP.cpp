/* Official Solution 1 */

class Solution {
public:
    //状态(i,j,k)表示在(i,j)处，提取了k个字母
    int dirs[4][2] = {{1,0},{0,1},{-1,0},{0,-1}};
    int extractMantra(vector<string>& matrix, string mantra) {
        int n = matrix.size(), m = matrix[0].size();
        vector<tuple<int,int,int>> q = {{0,0,0}};
        bool vis[105][105][105] = {0};
        vis[0][0][0] = 1;
        int step = 1;
        while (!q.empty()) {
            //每一步要不移动一次，要不提取一次
            vector<tuple<int,int,int>> nq;
            for (auto &[i, j, k] : q) {
                if (matrix[i][j] == mantra[k]) {
                    if (k + 1 == mantra.size())
                        return step;
                    if (!vis[i][j][k+1]) {
                        nq.push_back(make_tuple(i, j, k + 1));
                        vis[i][j][k+1] = 1;
                    }
                }
                else {
                    for (auto &d : dirs) {
                        int ni = i + d[0], nj = j + d[1];
                        if (ni >= n || ni < 0 || nj >= m || nj < 0) continue;
                        if (!vis[ni][nj][k])  {
                            nq.push_back(make_tuple(ni, nj, k));
                            vis[ni][nj][k] = 1;
                        }
                    }
                }
            }
            q = move(nq);
            step++;
        }
        return -1;
    }
};


/* Original Solution 1, 25 test cases passed */
class Solution {
public:
    int extractMantra(vector<string>& matrix, string mantra) {
        const int chNum = 26;
        int rows = matrix.size();
        int cols = matrix.front().size();
        int len = mantra.length();
        int minMove = INT_MAX;
        vector<vector<int>> chPos(chNum);

        auto isMatch = [&]() {
            int gridMask = 0;
            int targetMask = 0;
            const int startCh = 'a';

            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    int id = matrix[i][j] - 'a';

                    chPos[id].emplace_back(i * cols + j);
                    gridMask |= 1 << id;
                }
            }


            for (char ch : mantra) {
                targetMask |= 1 << (ch - 'a');
            }

            return (gridMask & targetMask) == targetMask;
        };

        if (isMatch() == false) {
            return -1;
        }

        vector<vector<vector<int>>> dp(rows, vector<vector<int>>(cols, vector<int>(len + 1, INT_MAX)));

        dp[0][0][0] = 0;

        for (int index = 0; index < len; index++) {
            for (int x = 0; x < rows; x++) {
                for (int y = 0; y < cols; y++) {
                    if (dp[x][y][index] == INT_MAX) {
                        continue;
                    }
                
                    int id = mantra[index] - 'a';

                    for (auto& nextPos : chPos[id]) {
                        int i = nextPos / cols;
                        int j = nextPos % cols;

                        dp[i][j][index + 1] = min(dp[i][j][index + 1], dp[x][y][index] + abs(x - i) + abs(y - j) + 1);


                    }
                }
            }
        }

        int ans = INT_MAX;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                ans = min(ans, dp[i][j][len]);
            }
        }

        return ans;

    }
};
