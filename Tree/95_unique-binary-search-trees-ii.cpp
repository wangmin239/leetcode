/* Original Solution 1 */
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    vector<TreeNode*> generateTrees(int n) {
        vector<TreeNode*> ans;
        auto append = [](vector<TreeNode*>& head, vector<TreeNode*>& tail) {
            for (auto&& ele : tail) {
                head.push_back(ele);
            }
        };


        auto dfs = [&](int val, int leftCnt, int rightCnt, auto&& self) -> vector<TreeNode*> {
            vector<TreeNode*> leftChildren, rightChildren, parent;

            if (leftCnt != 0) {
                for (int i = val - leftCnt; i < val; i++) {
                    auto left = self(i, i - (val - leftCnt), val - i - 1, self);
                    append(leftChildren, left);
                };
            }

            if (rightCnt != 0) {
                for (int i = val + 1; i <= val + rightCnt; i++) {
                    auto right = self(i, i - val - 1, val + rightCnt - i, self);
                    append(rightChildren, right);
                }
            }

            if (leftChildren.empty()) {
                leftChildren.push_back(nullptr);
            }

            if (rightChildren.empty()) {
                rightChildren.push_back(nullptr);
            }

            for (auto& left : leftChildren) {
                for (auto& right : rightChildren) {
                    parent.emplace_back(new TreeNode(val, left, right));
                }
            }

            return parent;
        };

        for (int i = 1; i <= n; i++) {
            auto root = dfs(i, i - 1, n - i, dfs);
            append(ans, root);
        }

        return ans;
    }
};


/* Official Solution 1 */
class Solution {
public:
    vector<TreeNode*> generateTrees(int start, int end) {
        if (start > end) {
            return { nullptr };
        }
        vector<TreeNode*> allTrees;
        // 枚举可行根节点
        for (int i = start; i <= end; i++) {
            // 获得所有可行的左子树集合
            vector<TreeNode*> leftTrees = generateTrees(start, i - 1);

            // 获得所有可行的右子树集合
            vector<TreeNode*> rightTrees = generateTrees(i + 1, end);

            // 从左子树集合中选出一棵左子树，从右子树集合中选出一棵右子树，拼接到根节点上
            for (auto& left : leftTrees) {
                for (auto& right : rightTrees) {
                    TreeNode* currTree = new TreeNode(i);
                    currTree->left = left;
                    currTree->right = right;
                    allTrees.emplace_back(currTree);
                }
            }
        }
        return allTrees;
    }

    vector<TreeNode*> generateTrees(int n) {
        if (!n) {
            return {};
        }
        return generateTrees(1, n);
    }
};
