//Brute Force approach:
// class Solution {
// public:
//     void deleteNode(ListNode* node) {
//         ListNode* prev = NULL;

//         while(node != NULL && node->next != NULL) {
//             node->val = node->next->val;

//             prev = node;

//             node = node->next;
//         }

//         prev->next = NULL;
//         delete(node);
//     }
// };

// N = num of nodes from given node to end of ll
// TC: O(N)
// the while loop visits every remaining node once to shift its value 

// SC: O(1)

//Optimal Approach
class Solution {
public:
    void deleteNode(ListNode* node) {
        ListNode* temp = node->next;

        node->val = temp->val;

        node->next = temp->next;

        delete temp;
    }
};

// TC: O(1)
// Regardless of how long the list is it always performs the same 4 const-time operations
// SC: O(1)
