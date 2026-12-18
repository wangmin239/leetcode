/* Official Solution 1 */
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = (int)nums.size();
        vector<long long> s(n + 1, 0), c(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            s[i + 1] = s[i] + nums[i];
            c[i + 1] = c[i] + cost[i];
        }

        vector<long long> f(n + 1, LLONG_MAX);
        f[0] = 0;
        for (int i = 1; i <= n; ++i) {
            for (int j = 0; j < i; ++j) {
                long long val = f[j] + s[i] * (c[i] - c[j]) + 1LL * k * (c[n] - c[j]);
                f[i] = min(f[i], val);
            }
        }
        return f[n];
    }
};

/* Official Solution 2 */
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = (int)nums.size();
        vector<long long> s(n + 1, 0), c(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            s[i + 1] = s[i] + nums[i];
            c[i + 1] = c[i] + cost[i];
        }

        vector<long long> f(n + 1, 0);
        vector<int> q(n + 1);
        int head = 0, tail = 0;
        q[tail++] = 0;

        for (int i = 1; i <= n; ++i) {
            long long slope = s[i] + k;
            while (tail - head >= 2) {
                int a = q[head], b = q[head + 1];
                if (f[b] - f[a] <= slope * (c[b] - c[a])) {
                    ++head;
                } else {
                    break;
                }
            }

            int j = q[head];
            f[i] = f[j] + s[i] * (c[i] - c[j]) + 1LL * k * (c[n] - c[j]);

            while (tail - head >= 2) {
                int a = q[tail - 2], b = q[tail - 1];
                if ((f[b] - f[a]) * (c[i] - c[b]) >= (f[i] - f[b]) * (c[b] - c[a])) {
                    --tail;
                } else {
                    break;
                }
            }
            q[tail++] = i;
        }
        return f[n];
    }
};


/* Official Solution 3 */
struct Vec {
    long long x, y;
    Vec operator-(const Vec& b) { return {x - b.x, y - b.y}; }
    long long det(const Vec& b) { return x * b.y - y * b.x; }
    long long dot(const Vec& b) { return x * b.x + y * b.y; }
};

class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int total_cost = reduce(cost.begin(), cost.end());

        deque<Vec> q = {{0, 0}};
        int sum_num = 0, sum_cost = 0;
        for (int i = 0; i < nums.size(); i++) {
            sum_num += nums[i];
            sum_cost += cost[i];

            Vec p = {-sum_num - k, 1};
            while (q.size() > 1 && p.dot(q[0]) >= p.dot(q[1])) {
                q.pop_front();
            }

            // 一边算 DP 一边构建下凸包
            p = {sum_cost, p.dot(q[0]) + 1LL * sum_num * sum_cost + k * total_cost};
            while (q.size() > 1 && (q.back() - q[q.size() - 2]).det(p - q.back()) <= 0) {
                q.pop_back();
            }
            q.push_back(p);
        }
        return q.back().y;
    }
};
