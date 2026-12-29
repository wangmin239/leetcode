/* Original Solution 1 */
class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = lights.size();
        vector<int> rightMost(n, 0);
        const int step = 3;
        int cnt = 0;
        int rightBulbId = -1;

        for (int i = 0; i < n;  i++) {
            int v = lights[i];

            if (v > 0) {
                rightBulbId = max(rightBulbId, min(n - 1, i + v));
                rightMost[i] = rightBulbId;
                continue;
            }

            if (rightBulbId < i) {
                rightBulbId = -1;
            }

            rightMost[i] = rightBulbId;
        }

        int leftBulb = n;

        for (int i = n - 1; i >= 0 && leftBulb > 0; i--) {
            if (rightMost[i] >= leftBulb - 1) {
                leftBulb = min(leftBulb, i - lights[i]);
                continue;
            }

            while (i >= 0 && rightMost[i] == -1) {
                --i;
            }

            if (leftBulb <= i) {
                continue;
            }
            int distance = leftBulb - i - 1;
            cnt += (distance + step - 1) / step;
            leftBulb =  i - static_cast<int>(distance % step != 0);
        }

        return cnt;
    }
};


/* Official Solution 1 */
class Solution {
public:
    int minLights(vector<int>& lights) {
        const int n = static_cast<int>(lights.size());
        vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            const int v = lights[i];
            if (v > 0) {
                ++diff[max(0, i - v)];
                --diff[min(n, i + v + 1)];
            }
        }
        ++diff[n];

        int isLit = 0, len = 0;
        int ans = 0;
        for (int i = 0; i <= n; ++i) {
            isLit += diff[i];

            if (isLit > 0) {
                ans += (len + 2) / 3;
                len = 0;
            } else {
                ++len;
            }
        }

        return ans;
    }
};
