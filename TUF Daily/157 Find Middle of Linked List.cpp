/*
Definition of singly linked list:
struct ListNode
{
    int val;
    ListNode *next;
    ListNode()
    {
        val = 0;
        next = NULL;
    }
    ListNode(int data1)
    {
        val = data1;
        next = NULL;
    }
    ListNode(int data1, ListNode *next1)
    {
        val = data1;
        next = next1;
    }
};
*/
//Two pass brute force finds the middle node by first counting the total number of nodes, then traversing halfway through the list 

// First Pass: traverse the entire linked list from head to nullptr to find the total length of n 

// Second Pass(Find Middle): Reset a pointer to head and advance it n / 2 times 
// odd length (n = 5): 5 / 2 = 2 steps from head lands on the 3rd node  
// even length(n = 6): 6 / 2 = 3 steps from head lands on the 4th node (the second middle)

// class Solution {
// public:
//     ListNode* middleOfLinkedList(ListNode* head) {
//         //pass 1 count the total number of nodes 
//         int count = 0;
//         ListNode* temp = head;
//         while(temp != nullptr) {
//             count++;
//             temp = temp->next;
//         }

//         //pass 2 move the (count / 2)th node (0-indexed)
//         int midSteps = count / 2;
//         temp = head;
//         for (int i = 0; i < midSteps; i++) {
//             temp = temp->next;
//         }

//         return temp;
//     }
// };

// TC: O(N)
// N is the number of nodes in the linked list 
// The first pass takes N steps and the second pass takes N/2 steps 

// SC: O(1) we are using just single pointer temp

class Solution {
public:
    ListNode* middleOfLinkedList(ListNode* head) {
        ListNode* slow = head;
        ListNode* fast = head;

        while (fast != nullptr && fast->next != nullptr) {
            slow = slow->next;
            fast = fast->next->next;
        }

        return slow;
    }
};

// TC: O(N/2)
// SC: O(1)