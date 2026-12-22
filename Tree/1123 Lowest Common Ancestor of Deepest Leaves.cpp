//Two pass DFS with Hash Map:
class Solution {
public:
    //map stores {node's value, depth}
    unordered_map<int, int> mp; 
    int maxDepth = 0;

    TreeNode* LCA(TreeNode* root) {
        if(root == NULL || mp[root->val] == maxDepth) {
            return root;
        }

        TreeNode* l = LCA(root->left); //l stores what the left subtree returns
        TreeNode* r = LCA(root->right); //r stores what the right subtree returns
        //these returned pointers can be:
        // - A deepest leaf, if that subtree contains one 
        // - An LCA, if that subtree contains deepest leaves on both sides 
        // - NULL if that subtree does not contain any deepest leaf

        //l is not NULL: We found a deepest leaf (or its LCA) in the left subtree
        //r is not NULL: We found a deepest leaf (or its LCA) in the right subtree
        //So deepest leaves exist on both sides of the current node
        //So, the curr node is LCA
        if(l && r) {
            return root;
        }

        //return whichever side has a result
        return l != NULL ? l : r;
    }

    //root: curr node we are visting d: depth of the curr node
    void depth(TreeNode* root, int d) {
        //if the current node is NULL, there is nothing to proccess so we return
        if(!root) {
            return;
        }

        maxDepth = max(maxDepth, d); //this ensures we always remember the greatest depth found so far
        mp[root->val] = d; //we store the current node's depth in our hash map 
        depth(root->left, d+1); //we move to left child, child is one level deeper than its parent 
        depth(root->right, d+1); //we move to right child, + 1 coz child is one level deeper than its parent
    }

    TreeNode* lcaDeepestLeaves(TreeNode* root) {
        depth(root, 0); //we start at root with depth 0

        return LCA(root);
    }
};

// TC: O(N)
// depth() visits all N nodes once O(N) 
// and LCA() vists up to N nodes once O(N)
// map insertion and lookups are O(1) 

// SC: O(N)
// unordered_map stores all N nodes 