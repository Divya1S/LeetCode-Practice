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
private:
    //returns {max_if_robbed, max_if_skipped} 
    pair<int, int> dfs(TreeNode* node) {
        if (!node) {
            return {0, 0};
        }

        auto left = dfs(node->left);
        auto right = dfs(node->right);

        //if we rob this node, we cannot rob its children 
        int rob_curr = node->val + left.second + right.second;

        //if we skip this node, take the best option from each child 
        int skip_curr = max(left.first, left.second) + max(right.first, right.second);

        return {rob_curr, skip_curr};
    }

public:
    int rob(TreeNode* root) {
        auto res = dfs(root);
        return max(res.first, res.second);
    }
};

// TC: O(N)
// Every node in the binary tree is visited exactly once during the DFS traversal, and each node performs O(1) work

// SC: O(H)
// space used is entirely recursion call stack, where H is the height of the tree:
// Worst case(skewed tree): O(N)
// Best case(balanced tree): O(logN) 