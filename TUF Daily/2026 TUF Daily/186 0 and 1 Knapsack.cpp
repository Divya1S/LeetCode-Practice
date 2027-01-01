//Recursion with Memoization
// class Solution{
// public:
//     int solve(int idx, int W, vector<int>& wt, vector<int> &val, vector<vector<int>>& memo) {
//         if(idx == 0) {
//             if(wt[0] <= W) return val[0];
//             return 0;
//         }

//         if(memo[idx][W] != -1) {
//             return memo[idx][W];
//         }

//         int notTake = 0 + solve(idx-1, W, wt, val, memo);
//         int take = INT_MIN;
//         if(wt[idx] <= W) {
//             take = val[idx] + solve(idx-1, W-wt[idx], wt, val, memo);
//         }

//         return memo[idx][W] = max(take, notTake);
//     }
//     int knapsack01(vector<int>& wt, vector<int>& val, int n, int W) {
//             if(n == 0 || W == 0) return 0;
//             vector<vector<int>> memo(n, vector<int>(W + 1, -1));
//             return solve(n-1, W, wt, val, memo);
//     }
// };

//Bottom-Up 2D DP (Tabulation)
// class Solution{
// public:
//     int knapsack01(vector<int>& wt, vector<int>& val, int n, int W) {
//             if(n == 0 || W == 0) return 0;
            
//             //2D DP table: dp[idx][cap] stores the max value achievable 
//             //using items from index 0...idx with a kanpsack capacity of 'cap'
//             vector<vector<int>> dp(n, vector<int>(W+1, 0));

//             //base case row: 0 for the first time (idx = 0) we can take it for any capacity that is at least wt[0]
//             for(int cap = wt[0]; cap <= W; cap++) {
//                 dp[0][cap] = val[0];
//             }

//             //Fill the remaining rows (items 1 to n-1)
//             for (int idx = 1; idx < n; idx++) {
//                 for (int cap = 0; cap <= W; cap++) {
//                     //op1: skip current item 
//                     int notTake = dp[idx-1][cap];

//                     //op2: Take current item 
//                     int take = INT_MIN;
//                     if(wt[idx] <= cap) {
//                         take = val[idx] + dp[idx - 1][cap - wt[idx]];
//                     }

//                     //store the better of the two choices in the 2D table 
//                     dp[idx][cap] = max(take, notTake);
//                 }
//             }
//         //final ans: considering all items (0....n-1) with full capacity W 
//         return dp[n-1][W];   
//     }
// };

// TC: O(n * W)
// two nested loops over n items and W + 1 capacities.
// SC: O(n * W)
// for the 2D dp table 

//Bottom Up 1D DP (Space-Optimized)
// Notice in the 2D code that dp[idx][...] only ever reads from the previous row (dp[idx - 1][...]) at the same column or to the left (cap - wt[idx]). This means we can collapse the 2D table into a single 1D array, as long as we update capacities from right to left.
class Solution{
public:
    int knapsack01(vector<int>& wt, vector<int>& val, int n, int W) {
            if(n == 0 || W == 0) return 0;
            
            //1D DP array: dp[cap] stores the max value achievable
            //for capacity 'cap' using the items processed so far 
            vector<int> dp(W + 1, 0);

            //base case: Initialize the 1D array using only the first item (idx = 0)
            for (int cap = wt[0]; cap <= W; cap++) {
                dp[cap] = val[0];
            }

            //Process remaining items one by one
            for (int idx = 1; idx < n; idx++) {
                //CRITICAL: Loop backwards from W down to wt[idx]
                //Going right-to-left ensures dp[cap - wt[idx]] still holds 
                //the value from previous item 
                //looping left-to-right would allow taking the same item multiple times (Unbounded Knapsack)
                for(int cap = W; cap >= wt[idx]; cap--) {
                    int notTake = dp[cap];
                    int take = val[idx] + dp[cap - wt[idx]];
                    dp[cap] = max(take, notTake);
                }
            }
        return dp[W];
    }
};

TC: O(n * W) 
same number of state transitions as the 2D version 

SC: O(W)
only single 1D arr of size W + 1