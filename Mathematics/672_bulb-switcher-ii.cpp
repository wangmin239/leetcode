/* Official Solution 1 */
class Solution {
public:
    int flipLights(int n, int presses) {
        unordered_set<int> seen;
        for (int i = 0; i < 1 << 4; i++) {
            vector<int> pressArr(4);
            for (int j = 0; j < 4; j++) {
                pressArr[j] = (i >> j) & 1;
            }
            int sum = accumulate(pressArr.begin(), pressArr.end(), 0);
            if (sum % 2 == presses % 2 && sum <= presses) {
                int status = pressArr[0] ^ pressArr[2] ^ pressArr[3];
                if (n >= 2) {
                    status |= (pressArr[0] ^ pressArr[1]) << 1;
                }
                if (n >= 3) {
                    status |= (pressArr[0] ^ pressArr[2]) << 2;
                }
                if (n >= 4) {
                    status |= (pressArr[0] ^ pressArr[1] ^ pressArr[3]) << 3;
                }
                seen.emplace(status);
            }
        }
        return seen.size();
    }
};

/* Official Solution 2 */
class Solution {
public:
    int flipLights(int n, int m) {
        if (m == 0) return 1;
        if (n == 1) return 2;
        
        // 当 m 足够大时，状态数达到上限 8（n>=3 时）
        m = min(m, 3);
        
        if (n == 2) {
            // n=2 时，m=1 有 3 种，m>=2 有 4 种
            return m == 1 ? 3 : 4;
        }
        
        // n >= 3
        if (m == 1) return 4;
        if (m == 2) return 7;
        return 8;
    }
};


/* Official Solution 3 */
class Solution {
public:
    int flipLights(int n, int m) {
        if (m == 0) return 1;
        n = min(n, 6); // 周期为 6，只看前 6 盏
        
        // 四个操作对应的掩码（对前 n 盏灯）
        int mask[4] = {0, 0, 0, 0};
        for (int i = 0; i < n; ++i) {
            if (i % 2 == 0) mask[1] |= (1 << i); // 偶数编号（0-indexed 的偶数 = 1-indexed 的奇数）
            else mask[2] |= (1 << i);            // 奇数编号
            if (i % 3 == 0) mask[3] |= (1 << i); // 3k+1 编号（0-indexed 的 i%3==0 对应 1-indexed 的 3k+1）
        }
        mask[0] = (1 << n) - 1; // 操作1：翻转所有
        
        unordered_set<int> states;
        // 枚举每个操作执行或不执行（共 2^4 = 16 种）
        for (int s = 0; s < (1 << 4); ++s) {
            int x = (1 << n) - 1; // 初始全亮
            for (int j = 0; j < 4; ++j) {
                if (s & (1 << j)) x ^= mask[j];
            }
            states.insert(x);
        }
        return states.size();
    }
};