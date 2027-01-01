//Recursion 
// class Solution {
//   public:
//    int n;

//    int solve(int i, vector<int>&coins, int amount) {
//         if (amount == 0) {
//             return 1;
//         }

//         if(i == n) {
//             return 0;
//         }

//         if(coins[i] > amount) {
//             return solve(i+1, coins, amount);
//         }

//         int take = solve(i, coins, amount - coins[i]);
//         int skip = solve(i+1, coins, amount);

//         return skip + take;
//    }

//    int count(vector<int>&coins, int N, int amount) {
//         n = coins.size();

//         return solve(0, coins, amount);
//     }
// };

//Recursion with Memoization 
class Solution {
  public:
   int n;
   const int MOD = 1e9 + 7;

   int solve(int i, vector<int>&coins, int amount, vector<vector<long long>>& dp) {
        if (amount == 0) {
            return 1;
        }

        if(i == n) {
            return 0;
        }

        if(dp[i][amount] != -1) {
            return dp[i][amount];
        }

        if(coins[i] > amount) {
            return dp[i][amount] = solve(i+1, coins, amount, dp);
        }

        long long take = solve(i, coins, amount - coins[i], dp);
        long long skip = solve(i+1, coins, amount, dp);

        return dp[i][amount] = (skip + take) % MOD;
   }

   int count(vector<int>&coins, int N, int amount) {
        n = coins.size();

        vector<vector<long long>> dp(n, vector<long long>(amount + 1, -1));

        return solve(0, coins, amount, dp);
    }
};

// TC: O(n * amount)
// each (i, amount) state is computed at most once 
// SC: O(n * amount) for the dp table plus O(n + amount) for recursion call stack 