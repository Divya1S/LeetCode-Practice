//Single Pass Post Order DFS:
//for every node return 2 things: 
// 1. The depth of the deepest node in its subtree 
// 2. The root node of the smallest subtree containing all the deepest nodes in that subtree
class Solution {
private: 
    //pair means function returns two values 
    //int : depth of the deepest node 
    //TreeNode* : pointer to the root of the required subtree 
    //if the function returns {3, node5} 
    //it means: the max depth in this subtree is 3
    //the root of the smallest subree containing all deepest nodes is node5
    pair<int, TreeNode*> dfs(TreeNode* node) {
        //!node mean: it checks whether the current node is nullptr (meaning there is no node)
        //{0, nullptr} 
        //depth is 0 bcoz no node exits 
        //there is no subtree root, so we return nullptr
        if (!node) {
            return {0, nullptr};
        }

        //we have used structured binding 
        //it allows us to unpack the 2 values returned by pair 
        //eg dfs(node->left) returns {3, 0}
        //this way we get information about both children
        auto [leftDepth, leftNode] = dfs(node->left);
        auto [rightDepth, rightNode] = dfs(node->right);

        //Comparing depths
        //left subtree is deeper 
        // +1 bcoz we are moving 1 level up from child to current node
        if (leftDepth > rightDepth) {
            return {leftDepth + 1, leftNode};
        }
        if(rightDepth > leftDepth) {
            return {rightDepth + 1, rightNode};
        }

        //for this case:
        // leftDepth + 1 gives the depth including the curr node 
        //node: gives us the curr node as the root of the answer
        return {leftDepth + 1, node};
    }

public:
    TreeNode* subtreeWithAllDeepest(TreeNode* root) {
        return dfs(root).second; //as dfs returns a pair {depth, TreeNode*} .second extracts the second value from the pair that is node2
    }
};

// TC: O(N)
// where N is the number of nodes in the tree 
// Every node is visited once in a single post-order traversal 

// SC: O(H)
// where H is the height of the tree accounting for recursion call stack 
// in a balanced binary tree this is O(logN)
// in skewed tree it reaches O(N)

// Method: 
// At each node we recursively query left and right subtrees for:
// 1. The max depth reachable within that subtree 
// 2. The candidate subtree root (lca) containing the deepest nodes in that subtree 

// Comparing the 2 depths at the current node determines which subtree holds the answer:
// - Left deeper than right: 
// All deepest nodes lie in the left subtree, so bubble up the left result 
// -Right deeper than left: 
// All deepest nodes lie in the right subtree, so bubble up the right result 
// Equal depths: 
// both sides reach same deepest level(or the current node itself is at that level when both children have equal depth) so the current node is the smallest subtree containing all of them 