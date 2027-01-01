//BFS
// class Solution {
// private:
//     void bfs(int row, int col, vector<vector<int>>& vis, vector<vector<char>>& grid) {
//         vis[row][col] = 1;
//         queue<pair<int, int>> q;
//         q.push({row, col});
//         int m = grid.size();
//         int n = grid[0].size();

//         while(!q.empty()) {
//             int row = q.front().first;
//             int col = q.front().second;
//             q.pop();

//             //traverse the neighbors and mark them it its a land 
//             for (int deltaRow = -1; deltaRow <= 1; deltaRow++) {
//                 for (int deltaCol = -1; deltaCol <= 1; deltaCol++) {
//                     int nRow = row + deltaRow;
//                     int nCol = col + deltaCol;

//                     if(nRow >= 0 && nRow < m && nCol >= 0 && nCol < n && grid[nRow][nCol] == '1' && !vis[nRow][nCol]) {
//                         vis[nRow][nCol] = 1;
//                         q.push({nRow, nCol});
//                     }
//                 }
//             }
//         }
//     }
// public:
//     int numIslands(vector<vector<char>>& grid) {
//         int m = grid.size();
//         int n = grid[0].size();

//         vector<vector<int>> vis(m, vector<int>(n, 0));

//         int count = 0;

//         for (int row = 0; row < m; row++) {
//             for (int col = 0; col < n; col++) {
//                 if(!vis[row][col] && grid[row][col] == '1') {
//                     count++;
//                     bfs(row, col, vis, grid);
//                 }
//             }
//         }
//         return count;
//     }
// };

// M = num of rows 
// N = num of cols 

// TC: O(M * N)
// Outer loop visit every cell once: O(M * N)
// each land cell ('1') is pushed into and popped from the BFS queue atmost once 
// for every popped cell your deltaRow and deltaCol loop runs 3 * 3 = 9 times (8 neigbors plus the cell itself)

// SC: O(M * N)
// visited matrix: O(M * N)
// BFS queue: in the worst case grid of all '1s' an 8 - directional BFS expands outward in a square wave rather than diamond. At any given step the queue holds at most O(M + N) cells 

//DFS
class Solution {
private:
    void dfs(int row, int col, vector<vector<int>>& vis, vector<vector<char>>& grid) {
        vis[row][col] = 1;

        int m = grid.size();
        int n = grid[0].size();

        //traverse all 8 neighbors 
        for (int deltaRow = -1; deltaRow <= 1; deltaRow++) {
            for (int deltaCol = -1; deltaCol <= 1; deltaCol++) {
                int nRow = row + deltaRow;
                int nCol = col + deltaCol;

                if (nRow >= 0 && nRow < m && nCol >= 0 && nCol <= n && grid[nRow][nCol] == '1' && !vis[nRow][nCol]) {
                    dfs(nRow, nCol, vis, grid);
                }
            }
        }
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();

        vector<vector<int>> vis(m, vector<int>(n, 0));

        int count = 0;

        for (int row = 0; row < m; row++) {
            for (int col = 0; col < n; col++) {
                if(!vis[row][col] && grid[row][col] == '1') {
                    count++;
                    dfs(row, col, vis, grid);
                }
            }
        }
        return count;
    }
};

// TC: O(M * N)
// Every cell is visited at most once 

// SC: O(M * N)
// vis matrix takes O(M * N) space 