// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

/* Original Solution 1 */
class Solution {
public:
    int firstBadVersion(int n) {
        int left = 1;
        int right = n;
        int mid;

        while (left < right) {
            mid = left / 2 + right / 2;

            if (isBadVersion(mid) == true) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        return left;
    }
};