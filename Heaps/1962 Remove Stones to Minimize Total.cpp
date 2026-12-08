//Using Sorting - TLE
// class Solution {
// public:
//     int minStoneSum(vector<int>& piles, int k) {
//         int n = piles.size();
        
//         while(k--) {
//             sort(piles.begin(), piles.end(), greater<int>()); //desc order

//             int largest = piles[0];
//             piles[0] = largest - (largest/2);
//         }

//         //calculate the remaining total stones
//         int result = 0;

//         for (int i = 0; i < n; i++) {
//             result += piles[i];
//         }

//         return result;
//     }
// };

// TC: O(k * nlogn)
// SC: O(logn) aux space

//Using Priority Queue
// class Solution {
// public:
//     int minStoneSum(vector<int>& piles, int k) {
//         int n = piles.size();
//         int sum = 0;
        
//         priority_queue<int> pq;
        
//         //push in the pq and calculate total sum
//         for (int i = 0; i < n; i++) {
//             pq.push(piles[i]);
//             sum += piles[i]; //total sum
//         }

//         while(k--) {
//             int max_ele = pq.top();
//             pq.pop();

//             int remove = max_ele / 2;
//             sum -= remove;
//             max_ele -= remove; //remove from max_ele as well
//             pq.push(max_ele); //push the updated pile back into the heap
//         }

//         return sum;
//     }
// };

// TC: O((n + k)logn) or O(nlogn + klogn)
// building the heap: pushing n elements into pq one by one takes O(nlogn)
// processing k operations: each iteration of the while loop performs one push() and one pop() taking O(logn) per iteration thus O(klogn) in total 

// SC: O(n)
// pq stores all n elements from piles 

//Quick Optimization 
//Reducing heap building stage from O(nlogn) to O(n)

class Solution {
public:
    int minStoneSum(vector<int>& piles, int k) {
        int n = piles.size();
        int sum = 0;
        
        //push in the pq and calculate total sum
        priority_queue<int> pq(piles.begin(), piles.end());
        sum = accumulate(piles.begin(), piles.end(), 0);

        while(k--) {
            int max_ele = pq.top();
            pq.pop();

            int remove = max_ele / 2;
            sum -= remove;
            max_ele -= remove; //remove from max_ele as well
            pq.push(max_ele); //push the updated pile back into the heap
        }

        return sum;
    }
};

// TC: O(n + klogn)
// building the heap takes: O(n)
// processing k operations of push() and pop() in pq: O(klogn)

// SC: O(n)