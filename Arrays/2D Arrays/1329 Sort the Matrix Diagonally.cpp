//diagonalSort
class Solution {
public:
    vector<vector<int>> diagonalSort(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();

        unordered_map<int, vector<int>> mp;

        //store diagonal elements 
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                mp[i-j].push_back(mat[i][j]);
            }
        }

        //sort 
        for (auto &it : mp) {
            sort(it.second.begin(), it.second.end());
        }

        //put back in sorted fashion 
        for (int i = m - 1; i >= 0; i--) {
            for(int j = n-1; j >= 0; j--) {
                mat[i][j] = mp[i-j].back();
                mp[i-j].pop_back();
            }
        }
        return mat;
    }
};

// m = number of rows 
// n = num of cols 

// TC: O(m * nlog(min(m,n))) avg case 
// grping elements: O(m * n) to insert all elements in unorderd_map
// sorting diagonals: O(m * nlog(min(m, n)))
// writing back: O(m * n)

// SC: O(m * n)