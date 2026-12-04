// 1. Brute Force Approach (Using an Array)
// If you aren't comfortable manipulating pointers yet, the easiest way is to extract all the values, sort them the way you want in an array, and then overwrite the linked list.

// Algorithm:
// Traverse the linked list and store the values of all odd-indexed nodes in an array.
// Traverse the linked list again and store the values of all even-indexed nodes in the same array.
// Traverse the linked list a third time, replacing each node's value with the values from your array one by one.

// class Solution {
// public:
//     ListNode* oddEvenList(ListNode* head) {
//         if (head == nullptr || head->next == nullptr) {
//             return head;
//         }

//         vector<int> arr;
        
//         // Step 1: Collect all odd-indexed values
//         ListNode* temp = head;
//         while (temp != nullptr) {
//             arr.push_back(temp->val);
//             if (temp->next == nullptr) break;
//             temp = temp->next->next;
//         }
        
//         // Step 2: Collect all even-indexed values
//         temp = head->next;
//         while (temp != nullptr) {
//             arr.push_back(temp->val);
//             if (temp->next == nullptr) break;
//             temp = temp->next->next;
//         }
        
//         // Step 3: Overwrite the linked list with the reordered values
//         temp = head;
//         int i = 0;
//         while (temp != nullptr) {
//             temp->val = arr[i];
//             i++;
//             temp = temp->next;
//         }
        
//         return head;
//     }
// };

// TC: O(N)
// We iterate through the list few time one for odd one for even and then to put back the values from array to ll, but it reamins linear.

// SC: O(N)
// We store every single value in an external array

// 2. Optimal Approach (In-Place Pointer Weaving)To achieve $\mathcal{O}(1)$ space, we cannot use an array. Instead, we have to physically rewire the connections so that all the odd-indexed nodes connect to each other, and all the even-indexed nodes connect to each other.

class Solution {
public:
    ListNode* oddEvenList(ListNode* head) {
        //If the list is empty or has 1 node then no rearrangements required 
        if (head == nullptr || head->next == nullptr) {
            return head;
        }

        //Initialize the pointers 
        ListNode* odd = head; //Starts at index 1
        ListNode* even = head->next; //Starts at index 2
        ListNode* evenHead = head->next; //Keeping track of the start of the even head

        //Traverse and Rewire 
        //Check the even and even->next as the even pointer is always ahead
        while (even != nullptr && even->next != nullptr) {
            odd->next = odd->next->next; //odd pointers skip the even node
            odd = odd->next; //move odd pointer forward 

            even->next = even->next->next; //even pointer skips the odd node 
            even = even->next; //Move even pointer forward 
        }

        //Connect the end of the odd list to the head of the even List 
        odd->next = evenHead;

        return head;
    }
};

// TC: O(N)
// We traverse the list exactly once.

// SC: O(1)
// We use just three pointers even, odd, evenHead