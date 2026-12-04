//BFS 
class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size(); //since we are given a square matrix the num of rows and cols is same

        //early exit if start or end cell is blocked 
        if (grid[0][0] == 1 || grid[n-1][n-1] == 1) {
            return -1;
        }

        //8 possible movement directions 
        int dr[8] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dc[8] = {-1, 0, 1, -1, 1, -1, 0, 1};

        queue<pair<int, int>> q; //row, column
        q.push({0, 0}); 
        grid[0][0] = 1; //mark as visited in place (we don't want to visit same cell again)

        int pathLength = 1; //starting cell itself counts as one cell in the path

        while(!q.empty()) {
            int levelSize = q.size();

            for(int i = 0; i < levelSize; i++) {
                auto [r, c] = q.front();
                q.pop();

                //reached the bottom right corner 
                if (r == n - 1 && c == n-1) {
                    return pathLength;
                }

                //explore all 8 neighbors
                for (int d = 0; d < 8; d++) {
                    int nr = r + dr[d];
                    int nc = c + dc[d];

                    if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] == 0) {
                        grid[nr][nc] = 1; //mark visited before pushing it in queue
                        q.push({nr, nc});
                    }
                }
            }
            pathLength++; //this executes after we have finished processing every cell at the current level 
        }

        return -1; //No clear path found
    }
};

// Note: in this solution 1 represents both the blocked cells and cells that have already been visited.
//Why do we increment pathLength++; this pathLength just once?
//Bcoz every cell at the same BFS level has the same shortest path length from the starting cell 
//We don't increment for every incividual neighbor 
//We increment only when we move to next level

// N = dimension of N x N grid

// TC: O(N^2)
// Each cell is enqueued and visited at most once (since it is immediately marked as 1)
// and checking its neighbors using dr and sc takes O(1) time per call 

// SC: O(N^2)
// worst case for BFS queue 
// the dr and dc arrays takes O(1) space 