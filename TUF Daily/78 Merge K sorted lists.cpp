/*
Definition of singly linked list:
struct ListNode
{
    int val;
    ListNode *next;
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
//Using Min-Heap
// Steps:
// 1. Put the first node of every non-empty list into a min-heap
// 2. Extract the smallest node from the heap 
// 3. Attach it to our result linked list 
// 4. Put the extracted node's next into min-heap 
// 5. Repeact until the heap becomes empty 

class Solution {
    struct Compare {
        bool operator()(ListNode* a, ListNode* b) {
            return a->val > b->val; // Min-heap based on node value
        }
    };

public:
    ListNode* mergeKSortedLists(vector<ListNode*> &head) {
        //vector<ListNode*> head = {list1, list2, list3};
        //here head contains the starting address of each linked list

        priority_queue<ListNode*, vector<ListNode*>, Compare> minHeap;

        //why are we storing node pointers instead of node values?
        //bcoz we need to build the final linked list using original nodes 
        //we don't need to create new nodes for every value we can simply connect the existing nodes using their next pointers

        //Push the head of each non-empty list into the min-heap
        for (ListNode* listHead : head) {
            if (listHead != nullptr) {
                minHeap.push(listHead);
            }
        }

        //create a dummy node it is an extra node that helps us build our result linked list easily 
        ListNode dummy(-1);

        //tail initially points to (tail -> dummy(-1))
        //tail always points to last node of the merged linked list 
        //whenever we add a new node we move tail forward
        ListNode* tail = &dummy;

        //Repeatedly pop the smallest node and push its next node
        while (!minHeap.empty()) {
            ListNode* smallest = minHeap.top();
            minHeap.pop();

            //attach smallest node to result 
            //tail points to last node of result(merged linked list)
            tail->next = smallest;
            tail = tail->next;

            //push next node into the heap 
            if (smallest->next != nullptr) {
                minHeap.push(smallest->next);
            }
        }

        return dummy.next;
        //dummy(-1)->1->1->2->3->4->4->5->6 
        //We do not want to return the dummy node because it contains -1 
    }
};

// k = number of linked lists 
// N = total number of nodes across all lists

// TC: O(Nlogk)
// Every node is pushed and popped from the heap once 
// bcoz the heap never holds more than k nodes each operation takes O(k)

// SC: O(k)
// the min-heap stores at most one node from each of the k lists at any time 
// existing nodes are relinked in-place with no extra node allocations


//Iterative Divde and Conquer (bottom up merging)
class Solution {
    ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
        ListNode dummy(-1);
        //tail is initially pointing to (tail -> dummy(-1))
        //tail always points to last node in our merged linked list 
        ListNode* tail = &dummy;

        while (l1 != nullptr && l2 != nullptr) {
            if (l1->val <= l2->val) {
                tail->next = l1;
                l1 = l1->next;
            } else {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }

        // Attach whichever list still has remaining nodes
        tail->next = (l1 != nullptr) ? l1 : l2;
        return dummy.next;
    }

public:
    ListNode* mergeKSortedLists(vector<ListNode*> &head) {
        int k = head.size();
        if (k == 0) return nullptr;

        // Merge lists in pairs with doubling intervals: 1, 2, 4, 8, 16,...
        for (int interval = 1; interval < k; interval *= 2) {
            for (int i = 0; i + interval < k; i += interval * 2) {
                head[i] = mergeTwoLists(head[i], head[i + interval]);
            }
        }

        return head[0];
    }
};

// TC: O(NlogK)
// SC: O(1)