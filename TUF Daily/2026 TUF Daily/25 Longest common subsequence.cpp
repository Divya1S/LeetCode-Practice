//Recursion with memoization
class Solution {
  public:
    int n, m;
    int t[1001][1001];
    int solve(string& str1, string& str2, int i, int j) {
        if(i >= n || j >= m) {
            return 0;
        }

        if(t[i][j] != -1) {
            return t[i][j];
        }

        if(str1[i] == str2[j]) {
            return t[i][j] = 1 + solve(str1, str2, i+1, j+1);
        }

        int include_i = solve(str1, str2, i+1, j);
        int include_j = solve(str1, str2, i, j+1);

        return t[i][j] = max(include_i, include_j);
    }

    int lcs(string str1, string str2) {
        n = str1.length();
        m = str2.length();

        memset(t, -1, sizeof(t));
        return solve(str1, str2, 0, 0);
    }
};

// TC: O(m * n)
// SC: O(m * n)