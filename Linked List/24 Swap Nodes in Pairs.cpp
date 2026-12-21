/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
//Recursive Solution: (Divide and Conquer)
//Idea: 
// Treat list as the first 2 nodes followed by a smaller linked list starting at second->next 
// Recursively swap the rest of the list attach that result to first->next 
// Point second->next back to first and return second as the new head 
// class Solution {
// public:
//     ListNode* swapPairs(ListNode* head) {
//         //base case: fewer than 2 nodes left to swap 
//         if(!head || !head->next) {
//             return head;
//         }

//         ListNode* first = head;
//         ListNode* second = head->next;

//         //Swap the remaining list and link it after 'first'
//         first->next = swapPairs(second->next);
//         second->next = first;

//         //second is now the head of this swapped pair 
//         return second;
//     }
// };

// TC: O(n)
// process 2 nodes per recursive call (n/2) total 

// SC: O(n)
// recursion stack holds up to n / 2 frames 

//Imp: 
// Recursion first travels all the way to the end of the linked list. Then, while returning, it swaps each pair.

//Iterative Solution: (Dummy Node and 3-pointer Rewiring)
// Idea:
// Attach a dummy node before head so the first pair is handled similar to other pair 
// Keep prev pointer right before the current pair 
// Rewire the 3 links to swap them 
// Then advance prev to first(now the tail of swapped pair)
// class Solution {
// public:
//     ListNode* swapPairs(ListNode* head) {
//         ListNode dummy(0, head); //extra node it contains(value = 0, next = head)
//         ListNode* prev = &dummy; //prev points to dummy node initially

//         while(prev->next && prev->next->next) { //we need atleast 2 nodes to swap
//             ListNode* first = prev->next; //checks if first node exists
//             ListNode* second = first->next; //checks if second node exits 
//             //now we have 2 nodes that we need to swap (say 1, 2)

//             //rewire pointers: prev->second->first->nextPair 
//             first->next = second->next; //make the next pointer of node 1 point to node 3
//             second->next = first; //node 2 points to node 1
//             prev->next = second; //dummy node points to 2 

//             //Advance prev to the end of newly swapped pair 
//             prev = first; //go to node immediately before 3 that is node 1
//         }

//         return dummy.next;
//     }
// };

// TC: O(n)
// each node is visited once 
// SC: O(1)

//Pointer to Pointer Solution (Double Pointer)
// Idea: 
// Instead of tracking the prev node hold the memory address of the pointer that points to current pair 
// Writing *pp = b automatically updates head on the first iteration and prev->next on every subsequent iteration eliminating the need for dummy node 

class Solution {
public:
    ListNode* swapPairs(ListNode* head) {
        //ListNode* head: means head is pointer that stores address of ll node 
        //ListNode** pp: 
        //It means pp is a pointer that stores the address of another pointer 
        //that is:
        //head points to a node 
        //pp points to the head pointer itself 
        //&head means the address of the head pointer variable 
        ListNode** pp = &head;
        ListNode* a; //points to first node of the pair 
        ListNode* b; //points to second node of the pair

        // [1, 2, 3, 4, 5] is the linked list 
        //then (a points to 1, head also points to 1) && (b points to 2)
        //a = *pp checks whether the first node exists 
        //b = a->next checks wheather the second node exists
        while((a = *pp) && (b = a->next)) {
            a->next = b->next; //make node 1 point to node 3 instead of node 2
            b->next = a; //currently 'b' points to node 2 and 'a' points to node 1 We want node 2 to point to node 1
            *pp = b; //pp points to head and b points to node 2
            //make the pointer variable that pp points to store the address of node 2

            //we have successfully swapped nodes 1 and 2
            
            //after swapping the first pair our linked list is:
            //[2, 1, 3, 4, 5] 
            //a still points to node 1 
            //a->next is the pointer variable inside node 1 that points to node 3
            //&(a->next) means the address of that pointer variable 
            //it stores the address of node 3
            //pp does not point to node 3, it points to pointer variable that leads to node 3
            pp = &(a->next);
        }

        return head;
    }
};

// TC: O(n) single pass 
// SC: O(1)