// 1. Brute Force Approach (Count the Nodes)
// The most straightforward way to delete the middle node is to simply find out how many nodes exist in the list, divide that number by two to find the target index, and then traverse the list a second time to delete it.
// Algorithm:
// Traverse the entire linked list to count the total number of nodes (N).
// If there is only one node (N = 1), deleting the middle leaves an empty list, so return nullptr.
// Calculate the middle index as M = N / 2.
// Traverse the list again from the head, stopping exactly one node before the middle node (at index M - 1).
// Change the next pointer of this node to skip the middle node.
// Delete the middle node from memory and return the head.

// class Solution {
// public:
//     ListNode* deleteMiddle(ListNode* head) {
//         // Base case: If the list is empty or has only one node
//         if (head == nullptr || head->next == nullptr) {
//             return nullptr;
//         }
        
//         // Step 1: Count the total number of nodes
//         int count = 0;
//         ListNode* temp = head;
//         while (temp != nullptr) {
//             count++;
//             temp = temp->next;
//         }
        
//         // Step 2: Find the middle index
//         int mid = count / 2;
        
//         // Step 3: Traverse to the node JUST BEFORE the middle
//         temp = head;
//         for (int i = 0; i < mid - 1; i++) {
//             temp = temp->next;
//         }
        
//         // Step 4: Bypass and delete the middle node
//         ListNode* nodeToDelete = temp->next;
//         temp->next = temp->next->next;
//         delete nodeToDelete;
        
//         return head;
//     }
// };

// TC: O(N + N/2) = O(N)
// We make one full pass to count the nodes.
// Then we make the second half pass to reach the middle.

// SC: O(1)

// 2. Optimal Approach (Tortoise and Hare)
// We can optimize the time it takes by finding the middle in a single pass using the Slow and Fast pointer technique (Tortoise and Hare).

// The trick here is that we need to stop the slow pointer one node before the actual middle so we can change its next pointer. To do this, we simply give the fast pointer a "head start" by initializing it two steps ahead.

// Algorithm:

// Handle the base case: If there is 1 or 0 nodes, return nullptr.

// Initialize slow at the head.

// Initialize fast at head->next->next (skipping the first two nodes).

// Move slow by 1 step and fast by 2 steps until fast reaches the end of the list.

// Because fast had a head start, slow will naturally stop exactly one node before the middle.

// Skip the middle node, delete it, and return the head.

class Solution {
public:
    ListNode* deleteMiddle(ListNode* head) {
        //If the list is empty or has 1 one then return nullptr
        if (head == nullptr || head->next == nullptr) {
            return nullptr;
        }

        //Inititalize slow at head and fast two steps ahead 
        ListNode* slow = head;
        ListNode* fast = head->next->next;

        //Traverse until the fast reaches the end 
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        //slow is now pointing at a node exactly before the middle node 
        ListNode* nodeToDelete = slow->next;
        slow->next = slow->next->next; //bypass the middle node 

        delete nodeToDelete; //Free memory 

        return head;
    }
};

// TC: O(N/2) = O(N) 
// The fast pointer covers the list moving 2 steps at a time we find and delete the middle node in single pass.

// SC: O(1) 
// We are using just two pointers slow and fast 

