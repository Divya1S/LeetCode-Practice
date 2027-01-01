//Sorting approach
// class Solution {
// public:
//     int kthLargestElement(vector<int>& nums, int k) {
//         sort(nums.begin(), nums.end(), greater());
//         return nums[k-1];
//     }
// };

// TC: O(nlogn)
// SC: O(1)

//Using Min Heap
// class Solution {
// public:
//     int kthLargestElement(vector<int>& nums, int k) {
//         priority_queue<int, vector<int>, greater<int>> pq;

//         for (int &num : nums) {
//             pq.push(num);

//             if(pq.size() > k) {
//                 pq.pop();
//             }
//         }

//         return pq.top();
//     }
// };

// TC: O(nlogk)
// insertion and deletion operation takes O(logk)
// in worst case it is O(nlogn)