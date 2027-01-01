//Combinatorics(Most Optimal)
// To reach (m-1, n-1) from (0, 0) you must take exactly m-1 down moves and n-1 right moves, for a total of N = m + n - 2 moves. 
// The number of unique paths is simply the number of ways to choose which m-1 or (n-1) moves are down(or right): (m+n-1, m-1)

// class Solution {
// public:
//     int uniquePaths(int m, int n) {
//         int N = m + n - 2;
//         int r = min(m-1, n-1);
//         long long res = 1;

//         for (int i = 1; i <= r; i++) {
//             res = res * (N - r + i) / i;
//         }

//         return (int)res;
//     }
// };

// TC: O(min(m,n))
// loops runs min(n-1, n-1) times 

// SC: O(1)

//Space Optimized DP 
// The number of ways to reach (i, j) is the sum of ways to reach the cell directly above it (i-1, j) and the cell directly to its left(i, j-1)
// Since each row only depends on the previous row, you can compress the 2D DP table into a single 1D array 

class Solution {
public: 
    int uniquePaths(int m, int n) {
        vector<int> dp(n, 1);

        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[j] += dp[j-1];
            }
        }

        return dp[n-1];
    }
};

// TC: O(m * n)
// nested loops iterate through the grid cells 

// SC: O(n)