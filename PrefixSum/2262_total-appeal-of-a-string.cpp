/* Official Solution 1 */
class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        int n = s.size();
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            ans += 1LL * (i - last[c]) * (n - i);
            last[c] = i;
        }
        return ans;
    }
};

/* Official Solution 2 */
class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1); 
        long long ans = 0;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            sum += i - last[c];
            ans += sum;
            last[c] = i;
        }
        
        return ans;
    }
};

