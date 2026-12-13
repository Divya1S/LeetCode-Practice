//Brute-Force Recursion
// class Solution {
// public:
//     int solve(vector<int>& money, int i, int n) {
//         if(i >= n) {
//             return 0;
//         }

//         int steal = money[i] + solve(money, i + 2, n);
//         int skip = solve(money, i+1, n);

//         return max(steal, skip);

//     }
//     int houseRobber(vector<int>& money) {
//         int n = money.size();
//         if(n == 1) return money[0];

//         int excludeLast = solve(money, 0, n-1);
//         int excludeFirst = solve(money, 1, n);

//         return max(excludeFirst, excludeLast);
//     }
// };

// TC: O(2^n)
// At each house, the function branches into 2 recursive calls (steal and skip)
// running solve twice on n - 1 houses gieves 2 * O(2^n-1) = O(2^n)

// SC: O(n)
// the recursion stack 

//Recursion with Memoization
//Top Down DP
// class Solution {
// public:
//     int solve(vector<int>& money, int i, int n, vector<int>& dp) {
//         if(i >= n) {
//             return 0;
//         }

//         if(dp[i] != -1) {
//             return dp[i];
//         }

//         int steal = money[i] + solve(money, i + 2, n, dp);
//         int skip = solve(money, i+1, n, dp);

//         return dp[i] = max(steal, skip);

//     }
//     int houseRobber(vector<int>& money) {
//         int n = money.size();
//         if(n == 1) return money[0];

//         vector<int> dp1(n, -1);
//         int excludeLast = solve(money, 0, n-1, dp1);

//         vector<int> dp2(n, -1);
//         int excludeFirst = solve(money, 1, n, dp2);

//         return max(excludeFirst, excludeLast);
//     }
// };

// TC: O(n)
// each index from 0 to n - 1 is computed at most once per pass 

// SC: O(n) 
// for the dp arrays and the recursion call stack

//Space Optimized Bottom-Up DP
class Solution {
public:
    int solveLinear(vector<int>& money, int start, int end) {
        int prev2 = 0;
        int prev1 = 0;

        for (int i = start; i <= end; i++) {
            int steal = money[i] + prev2;
            int skip = prev1;
            int curr = max(steal, skip);

            prev2 = prev1;
            prev1 = curr;
        }

        return prev1;
    }
    int houseRobber(vector<int>& money) {
        int n = money.size();
        if (n == 0) return 0;
        if (n == 1) return money[0];

        int excludeLast = solveLinear(money, 0, n-2);

        int excludeFirst = solveLinear(money, 1, n-1);

        return max(excludeFirst, excludeLast);
    }
};

// TC: O(n)
// two linear passes over n-1 elements 

// SC: O(1)