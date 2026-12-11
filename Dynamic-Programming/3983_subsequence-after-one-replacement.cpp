/* Original Solution 1 Time Limit Exceeded 937 / 1000 testcases passed */
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int sLen = s.length();
        int tLen = t.length();

        if (sLen > tLen) {
            return false;
        }


        auto dfs = [&](int sPos, int tPos, bool isReplaced, auto&& self) -> bool {
            if (sPos == sLen) {
                return true;
            }

            if (tPos == tLen) {
                return false;
            }

            if (s[sPos] == t[tPos]) {
                return self(sPos + 1, tPos + 1, isReplaced, self);
            }

            bool ans = self(sPos, tPos + 1, isReplaced, self);

            if (isReplaced == false) {
                ans |= self(sPos + 1, tPos + 1, true, self);
            }

            return ans;
        };

        return dfs(0, 0, false, dfs);
    }
};


/* Official Solution 1 */
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) {
            return false;
        }

        int a = -1;
        int b = -1;

        for (char ch : s) {
            while (b + 1 < m && t[b + 1] != ch) {
                b++;
            }
            b = min(a + 1, b + 1);

            while (a + 1 < m && t[a + 1] != ch) {
                a++;
            }
            a++;

            if (b >= m) {
                return false;
            }
        }

        return true;
    }
};


/* Official Solution 2 */
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) {
            return false;
        }

        int a = 0;
        int b = 0;

        for (char ch : t) {
            b = max(a + 1, (b < n && ch == s[b]) ? b + 1 : b);

            if (a < n && ch == s[a]) {
                a++;
            }
        }

        return b >= n;
    }
};

/* Official Solution 3 */
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) {
            return false;
        }

        vector<int> suf(n + 1, -1);
        suf[n] = m;
        int j = m - 1;
        for (int i = n - 1; i >= 1; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }
            if (j < 0) {
                break;
            }
            suf[i] = j;
            j--;
        }

        int pre = -1;
        for (int i = 0; i < n; i++) {
            if (suf[i + 1] - pre >= 2) {
                return true;
            }
            pre++;
            while (pre < m && t[pre] != s[i]) {
                pre++;
            }
            if (pre >= m) {
                break;
            }
        }

        return false;
    }
};
