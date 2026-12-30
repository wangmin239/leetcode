/* Original Solution 1 */
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
       int cnt = 0;
       unordered_map<string, int> words;

       for (const string& ele : arr) {
           ++words[ele];
       }

       for (const string& ele : arr) {
           if (words[ele] == 1) {
               ++cnt;
           }

           if (cnt == k) {
               return ele;
           }
       }

       return "";
    }
};


/* Original Solution 2 */
class Solution {
public:
    string kthDistinct(vector<string>& arr, int k) {
       int n = arr.size();
       int id = 0;

       for (int i = 0; i < n; i++) {
           int diffCnt = 0;
           for (int j = 0; j < n; j++) {
               if (j != i && arr[j] != arr[i]) {
                   ++diffCnt;
               }
           }

           if (diffCnt == n - 1) {
               ++id;
           }

           if (id == k) {
               return arr[i];
           }
       }
       return "";
    }
};