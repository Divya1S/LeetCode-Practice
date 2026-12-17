//Using dfs
// class Solution {
// public:
//     int m, n;
//     void dfs(vector<vector<int>>& grid, int i, int j, vector<vector<bool>>& visited) {
//         if(i < 0 || i >= m || j < 0 || j >= n || visited[i][j] || grid[i][j] == 0) {
//             return;
//         }

//         visited[i][j] = true; //mark visited 

//         dfs(grid, i + 1, j, visited);
//         dfs(grid, i - 1, j, visited);
//         dfs(grid, i, j + 1, visited);
//         dfs(grid, i, j - 1, visited);
//     }
//     int numberofIslandsUtil(vector<vector<int>>& grid) {
//         int islands = 0;

//         vector<vector<bool>> visited(m, vector<bool>(n));

//         for (int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if(grid[i][j] == 1 && !visited[i][j]) {
//                     dfs(grid, i, j, visited);
//                     islands++;
//                 }
//             }
//         }

//         return islands;
//     }
//     int minDays(vector<vector<int>>& grid) {
//         m = grid.size();
//         n = grid[0].size();

//         int islands = numberofIslandsUtil(grid);
//         if(islands > 1 || islands == 0) {
//             return 0;
//         } 
//         else { //we have only one island 
//             //check if we can disconnect the grid in one day
//             for(int i = 0; i < m; i++) {
//                 for(int j = 0; j < n; j++) {
//                     if(grid[i][j] == 1) {
//                         grid[i][j] = 0; //convert to water 

//                         islands = numberofIslandsUtil(grid);

//                         if(islands > 1 || islands == 0) {
//                             return 1;
//                         }

//                         grid[i][j] = 1; //make it land again and now do to try next cell
//                     }
//                 }
//             }
//         }

//         return 2;
//     }
// };

// TC: O((m*n)^2)
// the initial call to 'numberofIslandsUtil' visits each cell at most once, taking O(m * n)
// in worst case (grid completely filled with 1s where no single removal disconnects it) the nested loops test all m * n cells 
// for each tested cell, 'numberofIslandsUtil' runs again in O(m * n) time 
// total time: (O(m * n) + O(m * n)) * O((m * n)) = O((m * n)^2)

// SC: O(m * n)
// visited matrix 
// dfs call can grow up to O(m * n)

//Tarjan's Algorithm 
// Instead of removing each land cell one by one and re-running DFS, you can check whether the island can be disconnected in 1 day in a single DFS pass by finding articulation points (cut vertices) using Tarjan's algorithm.

// An articulation point is any land cell whose removal splits a connected component into two or more disconnected components.

// Core Logic:
// In one pass over the grid, track three things:
// islands: Total number of connected components.
// landCount: Total number of 1s.
// hasArticulationPoint: Whether any cell satisfies Tarjan's cut-vertex conditions.

// From those three values, the answer is immediate:
// If islands != 1 (either 0 or more than 1), return 0.
// If landCount == 1, return 1 (removing the sole land cell leaves 0 islands; Tarjan's alone won't flag a single node as an articulation point).
// If hasArticulationPoint is true, return 1.
// Otherwise, return 2.

// How Tarjan's Identifies Articulation Points:
// During DFS, each visited land cell (r, c) gets two values:
// disc[r][c]: The timestamp when the cell is first discovered.
// low[r][c]: The smallest disc value reachable from (r, c)'s DFS subtree (including via at most one back-edge to an ancestor).
// A cell (r, c) is an articulation point if either condition holds:
// Root rule: (r, c) is the root of the DFS tree (parent == -1) and has more than 1 independent child in the DFS tree.
// Non-root rule: (r, c) is not the root, and it has a DFS child (nr, nc) such that low[nr][nc] >= disc[r][c] (meaning the child's subtree has no back-edge reaching above (r, c)).

class Solution {
public:
    int m, n, timer = 0;
    bool hasArticulationPoint = false;
    const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    void dfs(int r, int c, int pr, int pc, vector<vector<int>>& grid, vector<vector<int>>& disc, vector<vector<int>>& low) {
        disc[r][c] = low[r][c] = timer++;
        int children = 0;

        for (auto& d : dirs) {
            int nr = r + d[0];
            int nc = c + d[1];

            if(nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] == 0) {
                continue;
            }

            if (nr == pr && nc == pc) {
                continue; //skip direct parent in DFS tree
            }

            if(disc[nr][nc] == -1) {
                //Tree edge 
                children++;
                dfs(nr, nc, r, c, grid, disc, low);
                low[r][c] = min(low[r][c], low[nr][nc]);

                //Non-articulation point check 
                if (pr != -1 && low[nr][nc] >= disc[r][c]) {
                    hasArticulationPoint = true;
                }
            }
            else {
                //Back edge to an already visited ancestor 
                low[r][c] = min(low[r][c], disc[nr][nc]);
            }
        }

        //Root articulation point check 
        if (pr == -1 && children > 1) {
            hasArticulationPoint = true;
        }
    }

    int minDays(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();

        vector<vector<int>> disc(m, vector<int>(n, -1));
        vector<vector<int>> low(m, vector<int>(n, -1));

        int islands = 0;
        int landCount = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if(grid[i][j] == 1) {
                    landCount++;
                    if(disc[i][j] == -1) {
                        islands++;
                        dfs(i, j, -1, -1, grid, disc, low);
                    }
                }
            }
        }

        if(islands != 1) return 0;
        if (landCount == 1 || hasArticulationPoint) return 1;
        return 2;
    }
};

// TC: O(m * n)
// SC: O(m * n)