//Top Down Recursion
// class Solution {
// public:
//     int solve(vector<int>& nums, int i, int n) {
//         if(i >= n) {
//             return 0;
//         }

//         int take = nums[i] + solve(nums, i+2, n);
//         int skip = solve(nums, i+1, n);

//         return max(take, skip);
//     }
//     int rob(vector<int>& nums) {
//         int n = nums.size();

//         if (n == 1) return nums[0];

//         int excludeLast = solve(nums, 0, n-1);
//         int excludeFirst = solve(nums, 1, n);

//         return max(excludeFirst, excludeLast);
//     }
// };

// TC: O(2^n) 
// at each house you make 2 recursive choices (take or skip)
// forming a recursion tree that follows the Fibonacci recurrence 
// T(n) = T(n-1) + T(n-2)

// SC: O(n)

//Top Down DP with Memoization:
class Solution {
public:
    int solve(vector<int>& nums, int i, int n, vector<int>& dp) {
        if(i >= n) {
            return 0;
        }

        if(dp[i] != -1) {
            return dp[i];
        }

        int take = nums[i] + solve(nums, i+2, n, dp);
        int skip = solve(nums, i+1, n, dp);

        return dp[i] = max(take, skip);
    }
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];

        vector<int> dp1(n, -1);
        int excludeLast = solve(nums, 0, n-1, dp1);

        vector<int> dp2(n, -1);
        int excludeFirst = solve(nums, 1, n, dp2);

        return max(excludeFirst, excludeLast);
    }
};

// TC: O(n)
// each index i from 0 to n-1 is computed at most once per pass ans subsequent lookups take O(1) time 
// running 2 passes gives O(2n) which simplifies to O(n)

// SC: O(n)
// dp vector takes O(n) and the recursion stack takes O(n)