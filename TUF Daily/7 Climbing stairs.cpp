//Top down Recursion without Memoization - TLE
// class Solution {
// public:
//     int solve(int n) {
//         if (n < 0) {
//             return 0;
//         }
//         if (n == 0) {
//             return 1;
//         }

//         int one_step = solve(n-1);
//         int two_steps = solve(n-2);

//         return one_step + two_steps;
//     }
//     int climbStairs(int n) {
//         return solve(n);
//     }
// };

// TC: O(2^n)
// every call to solve(n) branches into 2 recursive calls solve(n-1) and solve(n-2) forming a binary recursion tree of height n 
// as in this idential subproblems are recomputed repeatedly

// SC: O(n)
// recursion call stack 

//Recursion with Memoization 
//Also called Top-Down DP
// class Solution {
// public:
//     int t[46]; //fixed array declaration
//     int solve(int n) {
//         if (n < 0) {
//             return 0;
//         }
//         if (n == 0) {
//             return 1;
//         }

//         if (t[n] != -1) {
//             return t[n];
//         }

//         int one_step = solve(n-1);
//         int two_steps = solve(n-2);

//         return t[n] = one_step + two_steps;
//     }
//     int climbStairs(int n) {
//         memset(t, -1, sizeof(t));
//         return solve(n);
//     }
// };

// TC: O(n)
// each state from 1 to n is solved once and stored in t
// every subsequent call to an already computed state returns immediately in O(1) time 
// SC: O(n)
// the recursion call stack reaches a maximum depth of n 
// The memoization array t takes O(n) space conceptually or O(1) strictly for the fixed size of 26 making total space O(n) 

//Bottom-Up DP 
// class Solution {
// public:
//     int climbStairs(int n) {

//         if(n == 1 || n == 2 || n == 3) {
//             return n;
//         }
        
//         //DP table where t[i] stores the number of unique ways to reach step i
//         vector<int> t(n+1);

//         t[0] = 0; //0 ways to reach step 0
//         t[1] = 1; //1 way to to reach step 1
//         t[2] = 2; //2 ways to reach step 2

//         for (int i = 3; i < n+1; i++) {
//             // Reach step i either from step (i-1) via 1 step or step (i-2) via 2 steps
//             t[i] = t[i-1] + t[i-2];
//         }

//         return t[n];
//     }
// };

// TC: O(n)
// single for loop 

// SC: O(n)
// vector of size n + 1

//Space optimized dp (best for interviews)
// if we look at bottom up DP approach calculating dp[i] only requires dp[i-1] and dp[i-2]
// we dont need to store the entire array we can just use two variables to keep track of the last 2 results. this is the optimal solution expected in most interviews 

class Solution {
public:
    int climbStairs(int n) {
        if (n <= 2) return n;

        int prev2 = 1; //ways to reach stair 1(i-2)
        int prev1 = 2; //ways to reach stair 2(i-1)
        int current = 0;

        for (int i = 3; i <= n; i++) {
            current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }

        return current;
    }
};

// TC: O(n) to iterate from 3 to n 
// SC: O(1) bcoz we use only 3 variables regardless of the input size