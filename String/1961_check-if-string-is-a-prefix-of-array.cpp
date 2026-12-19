/* Original Solution 1 */
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = words.size();
        string preStr;
        int totalLen = s.length();

        for (int i = 0; i < n && preStr.length() < totalLen; i++) {
              preStr.append(words[i]);
        }

        return preStr == s;
    }
};

/* Original Solution 2 */
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int n = words.size();
        int pos = 0;

        for (int i = 0; i < n; i++) {

            if (pos != s.find(words[i], pos)) {
                return false;
            }

            pos += words[i].length();

            if (pos == s.length()) {
                return true;
            }
        }

        return false;
    }
};



/* Official Solution 1 */
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int i = 0;
        int n = s.size();
        for (const string& word : words){
            for (char ch : word){
                if (i < n && ch == s[i]){
                    ++i;
                }
                else{
                    // s 提前遍历完成或当前字符不匹配
                    return false;
                }
            }
            if (i == n){
                // 此时满足前缀定义
                return true;
            }
        }
        // 遍历完成 words 时 s 仍未遍历完成
        return false;
    }
};



/* Official Solution 1 */
class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string_view t = s; // string_view 的 substr 不会复制子串
        int sum = 0;
        for (auto& word : words) {
            sum += word.size();
            if (sum > t.size() || word != t.substr(sum - word.size(), word.size())) {
                return false;
            }
            if (sum == t.size()) {
                return true;
            }
        }
        return false; // sum < t.size()
    }
};