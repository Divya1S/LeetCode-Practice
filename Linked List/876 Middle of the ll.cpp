// 1. Brute Force Approach
// The brute force approach involves traversing the linked list first to count the total number of nodes. Then, we reset the pointer to the head and traverse again to the (count / 2) + 1 position, which is the middle node.

// class Solution {
// public:
//     ListNode* middleNode(ListNode* head) {
//         //If the list is empty or has 1 element then return head 
//         if (head == nullptr || head->next == nullptr) {
//             return head;
//         }

//         ListNode* temp = head;
//         int count = 0;
//         while (temp != nullptr) {
//             count++;
//             temp = temp->next;
//         }

//         //Calculate the position of the middle node 
//         int mid = (count / 2) + 1;
//         temp = head;
//         //Traverse to the middle node 
//         while (temp != nullptr) {
//             mid = mid - 1; //I am looking at the node so decrease one from my middles count

//             if (mid == 0) { //If the middle has reached the count of zero this means we are at the middle element 
//                 break;
//             }
//             temp = temp->next; //We have not found the middle yet so go to the next node 
//         }

//         return temp;
//     }
// };

// TC: O(n + n/2) = O(n)
// We traverse the LL once to count the nodes.
// Then we traverse the LL to the mid to find the node 

// SC: O(1)
// It uses constant space.


// 2. Optimal Approach(Hare and Tortoise Algorithm): 
// This approach is where we use the Hare and Tortoise Algorithm.
// This is the concept of slow and fast pointer that is when the fast pointer is pointing to the end of the ll the slow pointer is exactly at the middle.

class Solution {
public:
    ListNode* middleNode(ListNode* head) {
        //Initialize both the slow and fast pointer to head 
        ListNode* slow = head;
        ListNode* fast = head;

        //Traverse using the slow and fast pointer 
        //We use fast and fast->next both to handle both even and odd length ll
        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next; //Move slow one step
            fast = fast->next->next; //Move fast two steps 
        }

        //The slow pointer is now at the middle node 
        return slow;
    }
};

// TC: O(n/2) 
// The fast pointer traverse 2 steps this making n/2 iterations 

// SC: O(1)
// We are using just 2 pointer that take constant space.