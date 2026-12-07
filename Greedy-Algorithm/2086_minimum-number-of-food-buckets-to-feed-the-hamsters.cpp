/* Original Solution 1 */
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int cnt = 0;
        int len = hamsters.length();
        const int maxDist = 2;

        for (int i = 0; i < len; i++) {
            if (hamsters[i] == '.') {
                continue;
            }

            int j = i;
            while (j < len && hamsters[j] == 'H') {
                j++;
            }

            if (j - i > maxDist) {
                return -1;
            }

            if (j - i == maxDist) {
                if (i == 0 || j == len) {
                    return -1;
                }

                if (hamsters[i - 1] == 'F') {
                    cnt += 1;
                } else {
                    cnt += 2;
                    hamsters[i - 1] = 'F';
                }
                hamsters[j] = 'F';
                i = j;
                continue;
            }

            if (i == 0) {
                if (j == len) {
                    return -1;
                }

                hamsters[j] = 'F';
                cnt += 1;
                i = j;
                continue;
            }

            if (hamsters[i - 1] == 'F') {
                i == j;
                continue;
            }

            hamsters[j] = 'F';
            cnt += 1;
            i = j;

        }

        return cnt;
    }
};


/* Official Solution 1 */
class Solution {
public:
    int minimumBuckets(string hamsters) {
        if (("H" + hamsters + "H").contains("HHH")) {
            return -1;
        }
        int cnt = 0; // "H.H" 的个数
        for (size_t i = 0; (i = hamsters.find("H.H", i)) != string::npos; i += 3) {
            cnt++;
        }
        return ranges::count(hamsters, 'H') - cnt;
    }
};


/* Official Solution 2 */
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int last_food = -2; // 上一个食物桶的位置
        int ans = 0;
        for (int i = 0; i < hamsters.size(); i++) {
            if (hamsters[i] == '.') {
                continue;
            }
            // 仓鼠
            if (last_food == i - 1) {
                // 左侧有食物桶，嚼嚼嚼
            } else if (i + 1 < hamsters.size() && hamsters[i + 1] == '.') { // 先考虑在右侧放食物桶
                last_food = i + 1;
                ans++;
            } else if (i > 0 && hamsters[i - 1] == '.') { // 再考虑在左侧放食物桶
                ans++; // 无需记录 last_food（太远了）
            } else { // 饿死了 X_X
                return -1;
            }
        }
        return ans;
    }
};


/* Official Solution 3 */
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.size();
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    ++ans;
                    // 直接跳过后续的两个位置
                    i += 2;
                }
                else if (i - 1 >= 0 && hamsters[i - 1] == '.') {
                    ++ans;
                }
                else {
                    return -1;
                }
            }
        }
        return ans;
    }
};