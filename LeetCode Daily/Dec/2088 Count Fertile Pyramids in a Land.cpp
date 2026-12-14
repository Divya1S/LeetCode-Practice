//DP combined with a grid-reversal trick to count both inverted and upright pyramids with the same function
class Solution {
public:
    int countInvertedPyramids(vector<vector<int>>& grid) {
        int rows = grid.size();
        int cols = grid[0].size();

        int result = 0;

        for (int i = 1; i < rows; i++) {
            for (int j = 1; j < cols-1; j++) {
                if (grid[i][j] && grid[i-1][j]) { //can grid[i][j] be apex of inverted pyramid (both the current cell and cell above should be non-zero)

                    //grid[i-1][j-1]  // Upper-left diagonal
                    //grid[i-1][j+1]  // Upper-right diagonal
                    grid[i][j] = min(grid[i-1][j-1], grid[i-1][j+1]) + 1;

                    //we subtract one bcoz the number of pyramids that would be formed would always be 1 less than its height
                    result += grid[i][j] - 1; 
                }
            }
        }

        return result;
    }

    int countPyramids(vector<vector<int>>& grid) {
        int result = countInvertedPyramids(grid); //count inverted pyramids

        reverse(grid.begin(), grid.end()); //top and bottom rows switch the position

        result += countInvertedPyramids(grid); //upright pyramids

        return result;
    }
};

// M = num of rows 
// N = num of cols

// TC: O(M * N)
// nested loops in countInvertedPyramids taking O(M * N)
// reverse() takes O(M) time 
// countInvertedPyramids runs twice so total time O(M * N)

// SC: O(1)
// grid is passed by reference