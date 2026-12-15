//Recursion 
// class Solution {
// public:
//     int n, m;
//     int solve(string& text1, string& text2, int i, int j) {
//         if(i >= m || j >= n) {
//             return 0;
//         }

//         if(text1[i] == text2[j]) {
//             return 1 + solve(text1, text2, i+1, j+1);
//         }

//         int include_i = solve(text1, text2, i+1, j);
//         int include_j = solve(text1, text2, i, j+1);

//         return max(include_i, include_j);
//     }
//     int longestCommonSubsequence(string text1, string text2) {
//         m = text1.length();
//         n = text2.length();

//         return solve(text1, text2, 0, 0);
//     }
// };

//Recursion using Memoization 
// class Solution {
// public:
//     int n, m;
//     vector<vector<int>> memo;

//     int solve(string& text1, string& text2, int i, int j) {
//         if(i >= m || j >= n) {
//             return 0;
//         }

//         if(memo[i][j] != -1) {
//             return memo[i][j];
//         }

//         if(text1[i] == text2[j]) {
//             return memo[i][j] = 1 + solve(text1, text2, i+1, j+1);
//         }

//         int include_i = solve(text1, text2, i+1, j);
//         int include_j = solve(text1, text2, i, j+1);

//         return memo[i][j] = max(include_i, include_j);
//     }
//     int longestCommonSubsequence(string text1, string text2) {
//         m = text1.length();
//         n = text2.length();

//         memo.assign(m, vector<int>(n, -1));
//         return solve(text1, text2, 0, 0);
//     }
// };

// TC: O(m * n)
// There are m*n unique (i,j) states 
// bcoz each state is computed at most once and does O(1) work the total time is proportional to the number of states 

// SC: O(m * n)
// The memo table uses O(m * n) space, and the recursion stack uses up to O(m+n) space in worst 

class Solution {
public:
    int longestCommonSubsequence(string text1, string text2) {

        //Ensure text2 is the shorter string for O(min(m,n)) space 
        if(text1.length() < text2.length()) {
            swap(text1, text2);
        }

        int m = text1.length();
        int n = text2.length();

        vector<int> prev(n+1, 0);
        vector<int> curr(n+1, 0);

        for (int i = m-1; i >= 0; i--) {
            for (int j = n-1; j >= 0; j--) {
                if(text1[i] == text2[j]) {
                    curr[j] = 1 + prev[j+1];
                } 
                else {
                    curr[j] = max(prev[j], curr[j+1]);
                }
            }

            swap(prev, curr);
        }

        return prev[0];
    }
};

// TC: O(m * n)
// SC: O(min(m,n))
// only 1D arrays of size n+1 are allocated
// n = len of the shorter string 