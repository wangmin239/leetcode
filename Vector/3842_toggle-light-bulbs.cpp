/* Original Solution 1 */
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> ans;
        const int maxNum = 104;
        int freq[maxNum] = {0};

        for (int bulb : bulbs) {
            ++freq[bulb];
        }

        for (int id = 0; id < maxNum; id++) {
            if (freq[id] & 0x1) {
                ans.push_back(id);
            }
        }

        return ans;
    }
};



/* Original Solution 2 */
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<int> ans;
        int n = bulbs.size();

        sort(bulbs.begin(), bulbs.end());

        for (int left = 0, right = 0; right < n; ) {
            while (right < n && bulbs[left] == bulbs[right]) {
                ++right;
            }

            if ((right - left) & 0x1) {
                ans.push_back(bulbs[left]);
            }

            left = right;
        }

        return ans;
    }
};



/* Official Solution 1 */
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        vector<bool> on(101, false);
        vector<int> ans;
        for (const int& bulb : bulbs) {
            on[bulb] = !on[bulb];
        }
        for (int i = 1; i <= 100; ++i) {
            if (on[i]) {
                ans.push_back(i);
            }
        }
        return ans;
    }
};



/* Official Solution 2 */
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        int cnt = 1;
        int n = bulbs.size();
        vector<int> ans;
        sort(bulbs.begin(), bulbs.end());
        for (int i = 0; i < n - 1; i++) {
            if (bulbs[i + 1] == bulbs[i]) {
                cnt++;
            } else {
                if (cnt & 1) {
                    ans.push_back(bulbs[i]);
                }
                cnt = 1;
            }
        }
        if (cnt & 1) {
            ans.push_back(bulbs[n - 1]);
        }
        return ans;
    }
};


/* Official Solution 3 */
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int, int> cnt;
        for (auto& i : bulbs) {
            cnt[i] ^= 1;
        }

        vector<int> ans;
        for (auto& [i, c] : cnt) {
            if (c) {
                ans.push_back(i);
            }
        }

        ranges::sort(ans);
        return ans;
    }
};
