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

//Iterative In-Place Reversal(In-Place Pointer Manipulation)
class Solution {
private:
    ListNode* getkthNode(ListNode* temp, int k) {
        k -= 1; //as temp is already pointing to 1st node (means we do not need to move to reach 1st node)
        while(temp != NULL && k > 0) {
            k--;
            temp = temp->next;
        }
        return temp;
    }

    ListNode* reverseLinkedList(ListNode* head) {
        ListNode* prev = nullptr;
        ListNode* curr = head;
        while(curr != nullptr) {
            ListNode* front = curr->next;
            curr->next = prev;
            prev = curr;
            curr = front;
        }
        return prev;
    }

public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode* temp = head;
        ListNode* prevLast = nullptr; //this represents the last node of previously reversed group
        //we need it bcoz after reversing the next group, we must connect the previous group to it
        //note: prevLast always points to the last node of the most recently reversed group

        while(temp != nullptr) {
            ListNode* kthNode = getkthNode(temp, k);
            
            //we don't have enough nodes so we keep this group unchanged
            if(kthNode == nullptr) {
                if(prevLast != nullptr) { //we have reversed atleast 1 group
                    prevLast->next = temp;
                }
                break; //no previous groups to connect
            }

            ListNode* nextNode = kthNode->next; //we save the node immediately after the current group because we are about to disconnect it and could lose access to remaining linked list
            kthNode->next = nullptr; //disconnect the current group
            reverseLinkedList(temp); //reverse the current group

            //connect the reversed group to the main linked list
            if(temp == head) { //is this a first group
                head = kthNode;
            }
            else { //this is not the first group
                prevLast->next = kthNode;
            }

            prevLast = temp;
            temp = nextNode;
        }
        return head;
    }
};

// TC: O(N)
// N is the number of nodes in the ll
// each node is visited atmost twice once by getKthNode to find the group boundary 
// and once by reverseLinkedList to reverse the pointers 

// SC: O(1)
// We are just changing links so no space is taken