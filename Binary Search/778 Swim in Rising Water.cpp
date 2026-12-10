//Binary Search on Answers + Depth First Search
// class Solution {
// public:
//     int n;
//     //4 directional movement vectors: down, up, right, left
//     vector<vector<int>> directions{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

//     bool possibleToReach(vector<vector<int>>& grid, int i, int j, int t, vector<vector<bool>>& visited) {

//         //out of bounds conditions, already visited, cell elevation exceeds current water level 't'
//         if (i < 0 || i >= n || j < 0 || j >= n || visited[i][j] == true || grid[i][j] > t) {
//             return false;
//         }

//         //mark the grid as visited
//         visited[i][j] = true;

//         //base case: reach the bottom-right destination
//         if (i == n - 1 && j == n - 1) {
//             return true;
//         }

//         //explore all 4 adjacent neighbors
//         for (const auto& dir : directions) {
//             int i_ = i + dir[0];
//             int j_ = j + dir[1];

//             if(possibleToReach(grid, i_, j_, t, visited)) {
//                 return true;
//             }
//         }

//         return false;
//     }

//     int swimInWater(vector<vector<int>>& grid) {
//         n = grid.size();
        
//         //min possible time is the starting cell's elevation
//         //max possible time is n * n - 1 (since elevations are a permutation of 0 to n^2-1)
//         int l = grid[0][0];
//         int r = n * n - 1;

//         int result = 0;
        
//         //Binary search for the minimum valid time 'mid'
//         while (l <= r) {
//             int mid = l + (r-l) / 2;

//             //fresh visited matrix for each DFS check
//             vector<vector<bool>> visited(n, vector<bool>(n, false));

//             if(possibleToReach(grid, 0, 0, mid, visited)) {
//                 result = mid; //valid path found; record answer
//                 r = mid - 1; //try to find a smaller valid time
//             } 
//             else {
//                 l = mid + 1; //not reachable, need a higher water level
//             }
//         }

//         return result;
//     }
// };

// TC: O(n^2 logn)
// binary search runs over the range [0, n^2-1] taking O(log(n^2)) = O(2logn) = O(logn) iterations
// in each iteration 'possibleToReach' runs a DFS that visits each cell in the n * n grid atmost once taking O(n^2) time 
// Multiplying two gives O(n^2 * logn)

// SC: O(n^2)
// visited matrix O(n^2)
// DFS recursion stack can reach a depth of O(n^2) in worst case 


//Dijkstra's Algorithm:
// Why Dijkstra's Algorithm?
// 1. Shortest path grid structure:
// You are moving from fixed start (0, 0) to a fixed target (n-1, n-1) across a 2D grid 
// which maps to a graph where cells are nodes and 4 directional steps are edges 
// 2. Bottleneck cost is monotonically non-decreasing:
// Instead of minimizing the sum of weights along a path, we are minimizing the maximum elevation encountered adding a cell to path can never decrease that maximum 
// just like how adding a non-negative edge weight in Dijkstra can never decrease a path sum 
// 3. Greedy optimality holds: 
// Because the cost never decreases, always expanding the currently reachable cell with the smallest required time guarantees that the first time you pop (n - 1, n - 1) from a min-heap, you have found the minimum possible time.

// class Solution {
// public:
//     int swimInWater(vector<vector<int>>& grid) {
//         int n = grid.size();

//         int dirs[4][2] = {{1,0}, {-1, 0}, {0, 1}, {0, -1}};

//         //min heap storing {time_required_to_reach_cell, row, col}
//         priority_queue<array<int, 3>, vector<array<int, 3>>, greater<array<int, 3>>> pq;
//         vector<vector<bool>> visited(n, vector<bool>(n, false));

//         //Start at (0, 0), water must be at least grid[0][0]
//         pq.push({grid[0][0], 0, 0});
//         visited[0][0] = true;

//         while(!pq.empty()) {
//             auto [time, r, c] = pq.top();
//             pq.pop();

//             //First time we pop the destination is guaranteed to be the min time 
//             if(r == n-1 && c == n - 1) {
//                 return time;
//             }

//             //explore all 4 adjacent neighbors 
//             for (auto &d : dirs) {
//                 int nr = r + d[0];
//                 int nc = c + d[1];

//                 if (nr >= 0 && nr < n && nc >= 0 && nc < n && !visited[nr][nc]) {
//                     visited[nr][nc] = true;
//                     int nextTime = max(time, grid[nr][nc]);
//                     pq.push({nextTime, nr, nc});
//                 }
//             }
//         }

//         return -1;
//     }
// };

// TC: O(n^2 logn)
// every cell in grid is pushed into and popped from the pq at most once (n^2 cells total)
// each pq push/pop takes O(log(n^2)) = O(2logn) = O(logn) time 
// In practice this runs faster than BS + DFS coz it stops as soon as (n-1, n-1) is popped rather than running multiple full traversals

// SC: O(n^2)
// visited matrix uses O(n^2)
// min heap at most holds O(n^2) entries in worst case 

//DSU (Union-Find)
// Why Union-Find?
// 1. Dynamic connectivity over time: Instead of searching for a path from scratch, view the grid as initially empty and "unlock" cells one by one as the water level t rises. The question becomes: at what earliest t do (0, 0) and (n - 1, n - 1) belong to the same connected component?

// 2. Monotonic edge additions (no deletions): Once a cell is submerged (grid[r][c] <= t), it stays submerged forever. Union-Find excels when connections are only added and never removed.

// 3. Permutation property eliminates sorting: Because the grid values are a permutation of 0 through n^2 - 1, you can bucket-map each elevation t directly to its (r, c) coordinates in O(n^2) time instead of sorting all cells in O(n^2log n) time.

class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // Path Compression
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]); // path compression
    }

    // Union by Rank
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        if (x_parent == y_parent) {
            return;
        }

        if (rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        }
        else { // rank[x_parent] == rank[y_parent]
            parent[x_parent] = y_parent;
            rank[y_parent] += 1;
        }
    }

    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        int total = n * n;

        parent.resize(total);
        rank.assign(total, 0);
        for (int i = 0; i < total; i++) {
            parent[i] = i;
        }

        vector<pair<int, int>> pos(total);
        for (int r = 0; r < n; r++) {
            for (int c = 0; c < n; c++) {
                pos[grid[r][c]] = {r,c};
            }
        }

        int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        //Raise water level t one step at a time 
        for (int t = 0; t < total; t++) {
            auto[r, c] = pos[t];
            int currId = r * n + c; //Flatten 2D coordinate to 1D DSU index

            for (auto &d : dirs) {
                int nr = r + d[0];
                int nc = c + d[1];

                if (nr >= 0 && nr < n && nc >= 0 && nc < n && grid[nr][nc] <= t) {
                    unionSets(currId, nr * n + nc);
                }
            }

            if (find(0) == find(total - 1)) {
                return t;
            }
        }

        return -1;
    }
};

// TC: O(n^2 * alpha(n^2)) = O(n^2)
// building pos lookup arr O(n^2)
// The main loop runs at most $n^2$ times, performing at most 4 unite calls and 2 find calls per iteration. With path compression and union by rank, each DSU operation takes O(alpha(n^2)) amortized time, where alpha is the inverse Ackermann function (at most 4 for any practical input).

// SC: O(n^2)
// pos array stores n^2 coordinate pairs 
// DSU parent and rank arrays each store n^2 integers 