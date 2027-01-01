/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int data;
 *     TreeNode *left;
 *     TreeNode *right;
 *      TreeNode(int val) : data(val) , left(nullptr) , right(nullptr) {}
 * };
 **/
// Recursive Solution DFS 
// class Solution {
// public:
//     int maxDepth(TreeNode* root) {
//         //it accepts one parameter that is pointer to the TreeNode object named root 
//         if (root == nullptr) {
//             return 0;
//         }

//         int leftDepth = maxDepth(root->left);
//         //-> arrow operator is used to access the left member of the TreeNode that root points to 
//         int rightDepth = maxDepth(root->right);
//         //root->right acesses the memory address of the right child node 
//         //It is performaing two operations at once 
//         //derefering the pointer and accessing the member of structure 
//         //as the root is declared as pointer it does not hold actual data it hold a memoery address since it is the mem address we cannot look inside it using a standard dot operator 
//         //the arrow operator is shorthand for (*root).right it tells CPU to do two things 
//         //go to physical mem address the root is pointing to and then look at the TreeNode objet stored there 
//         //once inside that object . is used to grab specific piece of data from there


//         return 1 + max(leftDepth, rightDepth);

//     }
// };

//TC: O(N)
// N is the number of nodes in the tree.
// Also visits every node exactly once to determine the depth.

//SC: O(H)
// H is the height of the tree
// in worst case for the skewed tree the sc goes t O(N) similar to the number of nodes in the tree 
// in best case for perfecly balanced tree it is O(logN)

class Solution {
public: 
    int maxDepth(TreeNode* root) {
        if (root == nullptr) {
            return 0;
        }

        queue<TreeNode*> q;
        q.push(root);
        int depth = 0;

        while (!q.empty()) {
            int levelSize = q.size();

            //Process all nodes at current level 
            for (int i = 0; i < levelSize; ++i) {
                TreeNode* currentNode = q.front();
                q.pop();

                if (currentNode->left != nullptr) {
                    q.push(currentNode->left);
                }

                if (currentNode->right != nullptr) {
                    q.push(currentNode->right);
                }
            }

            //Increment depth after fully traversing one level 
            depth++;
        }

        return depth;
    }
};

// TC: O(N)
// because each node is pop and push from the queue exactly once 

// SC: O(W) it is equal to max width of the tree 
// In worst case for the balanced tree it is O(N) roughtly N/ 2