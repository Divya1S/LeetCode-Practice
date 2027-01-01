//Recursion with Memoization
// class Solution {
// public:
//     typedef long long ll;
//     int n;
//     ll memo[1001];

//     ll solve(int l, int k, vector<ll>& prefixNums, vector<ll>& prefixCost) {
//         //base case
//         if(l == n) {
//             return 0;
//         }

//         if(memo[l] != -1) {
//             return memo[l];
//         }

//         ll best = LLONG_MAX;

//         ll costBeforeStart = (l > 0) ? prefixCost[l-1] : 0; 
//         ll remainingCostSum = prefixCost[n-1] - costBeforeStart; //[l...n-1] cost's sum

//         for(int r = l; r < n; r++) {
//             ll subarrayCostSum = prefixCost[r] - costBeforeStart; //[l...r] cost's sum

//             //current subarray l...r = X + Y
//             ll currSubArrayCost = (prefixNums[r] * subarrayCostSum) + (k * remainingCostSum);

//             best = min(best, currSubArrayCost + solve(r+1, k, prefixNums, prefixCost));
//         }

//         return  memo[l] = best;
//     }

//     ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
//         n = nums.size();

//         vector<ll> prefixNums(n);
//         vector<ll> prefixCost(n);

//         prefixNums[0] = nums[0];
//         prefixCost[0] = cost[0];

//         for (int i = 1; i < n; i++) {
//             prefixNums[i] = prefixNums[i - 1] + nums[i];
//             prefixCost[i] = prefixCost[i - 1] + cost[i];
//         }

//         memset(memo, -1, sizeof(memo));

//         return solve(0, k, prefixNums, prefixCost);
//     }
// };

// TC: O(N^2)
// calculating prefixNums and prefixCost takes a single loop of length N: O(N)
// memoized recursion (solve): 
// N possible states for starting index l (from 0 to n-1)
// for each state l, the for loop iterates r from l to n - 1 
// this runs N times for l = 0, N-1 times for l = 1.....resulting in N(N + 1)/2 iteration total

// SC: O(N)
// prefix arrs : O(N)
// recursion stack: O(N)

class Solution {
public:
    typedef long long ll;
    ll minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();

        vector<ll> prefixNums(n), prefixCost(n);

        prefixNums[0] = nums[0];
        prefixCost[0] = cost[0];

        for(int i = 1; i < n; i++) {
            prefixNums[i] = prefixNums[i-1] + nums[i];
            prefixCost[i] = prefixCost[i-1] + cost[i];
        }

        ll dp[1001];
        dp[n] = 0; //base case 

        for (int l = n - 1; l >= 0; l--) {
            ll costBeforeStart = (l > 0) ? prefixCost[l-1] : 0;
            ll remainingCostSum = prefixCost[n-1] - costBeforeStart;

            ll best = LLONG_MAX;
            for (int r = l; r < n; r++) {
                ll subarrayCostSum = prefixCost[r] - costBeforeStart;
                ll currentCost = prefixNums[r] * subarrayCostSum + k * remainingCostSum;

                best = min(best, currentCost + dp[r+1]); //solve(r+1)
            }
            dp[l] = best;
        }
        return dp[0]; //solve(0)
    }
};

// TC: O(N^2)
// prefix sum calculations: O(N)
// DP loops: O(N^2)

// SC: O(N)
