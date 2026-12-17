class Solution {
public:
    vector<vector<int>> transpose(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();

        vector<vector<int>> result(n, vector<int>(m)); //n*m

        for (int i = 0; i < m; i++){
            for (int j = 0; j < n; j++) {
                result[j][i] = matrix[i][j];
            }
        }

        return result;
    }
};

// TC: O(m * n)
//SC: O(m * n)

// Q) What if the input is always a square(shape) matrix?

// class Solution {
// public:
//     void transposeSquare(vector<vector<int>>& matrix) {
//         int n = matrix.size(); //since it is square rows == columns

//         for(int i = 0; i < n; i++){
//             //The gotcha is here j starts at i+1 not 0
//             for (int j = i + 1; j < n; j++){
//                 swap(matrix[i][j], matrix[j][i]);
//             }
//         }
//     }
// }

// TC: O(m * n)
// SC: O(1)