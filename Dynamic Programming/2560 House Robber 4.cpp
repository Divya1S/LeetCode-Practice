//Simple Recursion - TLE
// class Solution {
// public:
//     int n;
//     int solve(vector<int>& nums, int i, int k) {
//         if (k == 0) {
//             return 0; //no more house to be covered
//         }

//         if(i >= n) {
//             return INT_MAX;
//         }

//         int take = max(nums[i], solve(nums, i + 2, k - 1));

//         int skip = solve(nums, i+1, k);

//         return min(take, skip);
//     }

//     int minCapability(vector<int>& nums, int k) {
//         n = nums.size();

//         return solve(nums, 0, k);
//     }
// };

// TC: O(2^n)
// SC: O(n)

//Recursion with Memoization - TLE
// class Solution {
// public:
//     int n;
//     int solve(vector<int>& nums, int i, int k, vector<vector<int>>& memo) {
//         if (k == 0) {
//             return 0; //no more house to be covered
//         }

//         if(i >= n) {
//             return INT_MAX;
//         }

//         if(memo[i][k] != -1) {
//             return memo[i][k];
//         }

//         int take = max(nums[i], solve(nums, i + 2, k - 1, memo));

//         int skip = solve(nums, i+1, k, memo);

//         return memo[i][k] = min(take, skip);
//     }

//     int minCapability(vector<int>& nums, int k) {
//         n = nums.size();

//         vector<vector<int>> memo(n+1, vector<int>(k+1, -1));
//         return solve(nums, 0, k, memo);
//     }
// };

// TC: O(n * k) or O(n^2) in worst case 
// there are n * k unique (i,k) states in memo and each state does O(1) work

// SC: O(n * k) or O(n^2) in worst case 
// driven by 2D memo table plus the recursion call stack

// Why it gives TLE and MLE?
// n = 10^5 k = n+1/2 => 5 * 10^4
// So if we plug these value in the TC and SC we do around 10^9 operations and leetcode allows around 10^7 or 10^8 operations

//Binary Search on Answer combined with Greedy feasiblity check 
class Solution {
public:
    bool isPossible(vector<int>& nums, int mid, int k) {
        int house = 0;
        for (int i = 0; i < nums.size(); i++) {
            if(nums[i] <= mid) {
                house++;
                i++; // skipping adjacent house
            }
        }

        return house >= k; //we managed to rob atleast k houses
    }

    int minCapability(vector<int>& nums, int k) {
        int n = nums.size();

        int l = *min_element(nums.begin(), nums.end());
        int r = *max_element(nums.begin(), nums.end());

        int result = r;

        while(l <= r) {
            int mid = l + (r - l) / 2; 

            if (isPossible(nums, mid, k) == true) {
                result = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }

        return result;
    }
};

// n = length of nums and M = max(nums) - min(nums)

// TC: O(nlogM) often written as O(n log(max(nums)))
// finding the l and r with min_ele/max_ele takes O(n)
// the binary search loop runs O(logM) times 
// each iteraction scans nums once in O(n) time 

// SC: O(1)