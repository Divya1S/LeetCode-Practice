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


/**
 * Your Solution object will be instantiated and called as such:
 * Solution* obj = new Solution(head);
 * int param_1 = obj->getRandom();
 */

//Brute Force: 
class Solution {
public:
    vector<int> arr;
    Solution(ListNode* head) {
        ListNode* temp = head;

        while(temp != nullptr) {
            arr.push_back(temp->val);
            temp = temp->next;
        }
    }
    
    int getRandom() {
        int n = arr.size();

        int random_index = rand() % n; 

        return arr[random_index];
    }
};

// TC: 
// Solution(ListNode* head) (Constructor):O(N)
// traverse the entire linked list once, copying each node's value into arr (each push_back is amortized O(1))
// getRandom(): O(1)
// generating random index and accessing an element in a vector both take const time 

// SC: O(N)
// arr stores a copy of all N nodes values from the linked list 

