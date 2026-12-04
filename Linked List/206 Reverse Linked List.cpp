// 1. Brute Force Approach (Using a Stack)
// Explanation:
// This approach uses an auxiliary data structure (a stack). As we traverse the linked list, we push each node's value onto the stack. Since a stack follows LIFO (Last-In-First-Out) order, popping elements from the stack yields the values in reverse order. We then traverse the list a second time, overwriting node values with the popped values from the stack.

// class Solution {
// public:
//     ListNode* reverseList(ListNode* head) {
//         //Stack to store values of node
//         stack<int> st;

//         //Now we take a temp pointer to traverse the list 
//         ListNode* temp = head;

//         //Traverse and put all the node values in stack
//         while (temp != nullptr) {
//             st.push(temp->val);
//             temp = temp->next;
//         }

//         //Reset temp back to head 
//         temp = head;

//         //Reassign values from stack in reverse order 
//         while (temp != nullptr) {
//             temp->val = st.top();
//             st.pop();
//             temp = temp->next;
//         }

//         //Return the modified list head 
//         return head;
//     }
// };

// TC: O(n)
// We traverse the ll once to push all values in the stack.
// Second time to reassign the values back from the stack 

// SC: O(n)
// Stack space is used to store the values of n.

// 2. Optimal Approach (Iterative / Three-Pointer)
// Instead of modifying node values, this approach reverses the pointers directly in-place. By maintaining three pointers (prev, temp, and front), we rewire each node's next pointer to point to its predecessor (prev), advancing through the list step-by-step until the end is reached.

// class Solution {
// public:
//     ListNode* reverseList(ListNode* head) {
//         //initialize the prev pointer to null pointer 
//         ListNode* prev = nullptr;

//         //Start from the head of the list 
//         ListNode* temp = head;

//         //Traverse the list 
//         while (temp != nullptr) {

//             //Save the next node in front variable 
//             ListNode* front = temp->next;

//             //Reverse the current nodes pointer 
//             temp->next = prev;

//             //Move prev to current node 
//             prev = temp;

//             //Move to the next node
//             temp = front;
//         }

//         //Return the new head prev will now become the new head 
//         return prev;
//     }
// };

// TC: O(n)
// We traverse the list only once. Each ll pointers reversal takes constant time.

// SC: O(1) 
// All the pointer modifications are done in-place 

// 3. Recursive Approach
// This approach breaks the problem down recursively by reversing a list of N nodes into reversing a list of N - 1 nodes, down to the base case (an empty list or a single node). Once the base case is reached, the recursive function unwinds, reversing the pointer direction between adjacent nodes (front->next = head) and severing old forward links (head->next = nullptr).

class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        //Base case: If the list is empty or has one node 
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        //Recursively reverse rest of the list 
        ListNode* newHead = reverseList(head->next);

        //Store the next node (front)
        ListNode* front = head->next;

        //Make the next node pointer back to the current node 
        front->next = head;

        //Break the current nodes forward link to prevent cycle 
        head->next = nullptr;

        //Return the newhead of the reverse linked list 
        return newHead;
    }
};

// TC: O(n)
// The function recursively traverses to the end of the list and processes each node during unwinding.

// SC: O(n) Auxiliary stack space used by n system call stacks for n recursive call frames.
