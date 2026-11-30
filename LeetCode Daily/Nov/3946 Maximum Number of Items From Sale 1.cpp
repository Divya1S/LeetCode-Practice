//Recursion with Memoization also called as Top Down DP
class Solution {
public:
    int t[1001][1501];
    int solve(int n, int budget, int minPrice, vector<vector<int>>& items, vector<int>& copies) {
        if (n == 0) {
            return budget/minPrice;
        }

        if(t[n][budget] != -1) {
            return t[n][budget];
        }

        int take = 0;
        int price = items[n-1][1];

        if(price <= budget) {
            take = 1 + copies[n-1] + solve(n-1, budget - price, minPrice, items, copies);
        }

        int skip = solve(n-1, budget, minPrice, items, copies);

        return t[n][budget] = max(take, skip);
    }

    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> copies(n, 0);
        int minPrice = INT_MAX;

        for (int i = 0; i < n; i++) {
            minPrice = min(minPrice, items[i][1]);

            int copy = 0;
            for (int j = 0; j < n; j++) {
                if (i == j) continue;

                if (items[j][0] % items[i][0] == 0) 
                    copy++;
            }

            copies[i] = copy;
        }

        memset(t, -1, sizeof(t));

        return solve(n, budget, minPrice, items, copies);
    }
};

// N = Number of items 
// B = budget
// TC: O(N^2 + N * B)
// Nested loops to precompute copies takes O(N^2)
// the solve function has at most N * B unique states and each state is computed once in O(1) time 

// SC: O(N * B)
// The memo table t stores up to N * B states 
// The copies vector and the recursion call stack uses O(N) space 

//Bottom Up DP (Tabulation)
class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        vector<int> copies(n, 0);
        int minPrice = INT_MAX;

        for (int i = 0; i < n; i++) {
            minPrice = min(minPrice, items[i][1]);

            int copy = 0;
            for (int j = 0; j < n; j++) {
                if (i == j) continue;

                if (items[j][0] % items[i][0] == 0) 
                    copy++;
            }

            copies[i] = copy;
        }

        vector<vector<int>> t(n + 1, vector<int>(budget + 1, 0));
        
        for (int b = 0; b <= budget; b++) {
            t[0][b] = b / minPrice;
        }

        for (int i = 1; i <= n; i++) {
            for (int b = 0; b <= budget; b++) {
                int price = items[i - 1][1];
                int take = 0;

                if (price <= b) {
                    take = 1 + copies[i-1] + t[i - 1][b - price];
                }

                int skip = t[i - 1][b];

                t[i][b] = max(take, skip);
            }
        }

        return t[n][budget];
    }
};

// TC: O(N^2 + N * B)
// Precomputing copies with nested loops takes O(N^2)
// Initializing t[0] takes O(B)
// Filling DP table takes O(N * B)

// SC: O(N * B)
// 2D DP table t uses (N + 1) * (B + 1) space 
// The copies vector uses O(N) space 
// as it uses bottom up DP instead of recursion it avoids O(N) call-stack overhead