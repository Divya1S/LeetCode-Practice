// class Solution {
// public:
//     int rob(vector<int>& nums) {
//         int rob1 = 0, rob2 = 0;

//         for (int num : nums) {
//             int temp = max(num + rob1, rob2);
//             rob1 = rob2;
//             rob2 = temp;
//         }
//         return rob2;
//     }
// };

//Recursion
// class Solution {
// public:
//     int solve(vector<int>& nums, int i, int n) {
//         if (i >= n) {
//             return 0;
//         }

//         int take = nums[i] + solve(nums, i+2, n);
//         int skip = solve(nums, i+1, n);

//         return max(take, skip);
//     }
//     int rob(vector<int>& nums) {
//         int n = nums.size();

//         return solve(nums, 0, n);
//     }
// };

// TC: O(2^n) 
// at each index i the func branches into 2 recursive calls 
// one stepping forward by 1 (i + 1)
// and one stepping forward by 2 (i + 2)
// this gives the recurrence relation:
// T(n) = T(n-1) + T(n-2) + O(1)
// Standard upper bound: O(2^n) becoz each node is the recursion tree has up to 2 children and max depth of n

// SC: O(n)
// The deepest path in the recursion tree occurs when repeatedly taking the skip branch (i + 1) which puts at most n stack frames in memory

class Solution {
public: 
    int solve(vector<int>& nums, int i, int n, vector<int>& memo) {
        if (i >= n) {
            return 0;
        }

        if(memo[i] != -1) {
            return memo[i];
        }

        int take = nums[i] + solve(nums, i + 2, n, memo);
        int skip = solve(nums, i + 1, n, memo);

        return memo[i] = max(take, skip);
    }
    int rob(vector<int>& nums) {
        int n = nums.size();

        vector<int> memo(n, -1);

        return solve(nums, 0, n, memo);
    }
};

// TC: O(n)
// each index i from 0 to n - 1 is computed at most once

// SC: O(n) 
// for the memo arr plus O(n) for recursion