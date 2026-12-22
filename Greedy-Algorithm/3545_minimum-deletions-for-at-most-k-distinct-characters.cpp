/* Original Solution 1 */
class Solution {
public:
    int minDeletion(string s, int k) {
        const int chCnt = 26;
        int chArr[chCnt] = {0};
        int delCnt = 0;
        int len = s.length();
        int kinds = 0;

        for (int i = 0; i < len; i++) {
            ++chArr[s[i] - 'a'];
            kinds += static_cast<int>(chArr[s[i] - 'a'] == 1);
        }

        while (kinds-- > k) {
            int minCnt = len;
            int minId = 0;
            for (int i = 0; i < chCnt; i++) {
                if (chArr[i] > 0 && chArr[i] < minCnt) {
                    minCnt = chArr[i];
                    minId = i;
                }
            }

            delCnt += minCnt;
            chArr[minId] = 0;
        }

        return delCnt;
    }
};


/* Original Solution 1 */
class Solution {
public:
    int minDeletion(string s, int k) {
        const int chCnt = 26;
        int chArr[chCnt] = {0};
        int delCnt = 0;
        int len = s.length();

        for (int i = 0; i < len; i++) {
            ++chArr[s[i] - 'a'];
        }

        sort(begin(chArr), end(chArr));
        auto iter = lower_bound(begin(chArr), end(chArr), 0);

        while (end(chArr) - iter > k) {
            delCnt += *iter;
            ++iter;
        }

        return delCnt;
    }
};

/* Official Solution 1 */
class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> cnt(26);
        for (char c : s) {
            ++cnt[c - 'a'];
        }
        sort(cnt.begin(), cnt.end());
        return accumulate(cnt.begin(), cnt.end() - k, 0);
    }
};


/* Official Solution 2 */
class Solution {
public:
    int minDeletion(string s, int k) {
        int cnt[26]{};
        for (char b : s) {
            cnt[b - 'a']++;
        }

        ranges::sort(cnt);
        int ans = 0;
        for (int i = 0; i < 26 - k; i++) {
            ans += cnt[i];
        }
        return ans;
    }
};
