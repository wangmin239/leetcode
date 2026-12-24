/* Original Solution 1 */
class Solution {
public:
    int bulbSwitch(int n) {
        const int N = 1000000000;
        bitset<N> bulbs;

        for (int step = 1; step <= n; step++) {
            for (int j = step - 1; j < n; j += step) {
                bulbs.flip(j);
            }
        }
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            cnt += bulbs[i];
        }
        return cnt;
    }
};

/* Official Solution 1 */
class Solution {
public:
    int bulbSwitch(int n) {
        return sqrt(n + 0.5);
    }
};



