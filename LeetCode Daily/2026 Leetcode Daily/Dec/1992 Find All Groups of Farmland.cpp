//BFS
// class Solution {
// public:
//     int m;
//     int n;

//     vector<vector<int>> result;
//     vector<vector<int>> directions{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

//     void bfs(vector<vector<int>>& land, int i, int j, int& r2, int& c2) {
//         queue<pair<int, int>> que;
//         que.push({i, j});

//         while(!que.empty()) {
//             pair<int, int> p = que.front();
//             que.pop();

//             r2 = max(r2, p.first);
//             c2 = max(c2, p.second);

//             for(auto &dir : directions) {
//                 int nr = p.first + dir[0];
//                 int nc = p.second + dir[1];

//                 if(nr >= 0 && nr < m && nc >= 0 && nc < n && land[nr][nc] == 1) {
//                     land[nr][nc] = 0;
//                     que.push({nr, nc});
//                 }
//             }
//         }
//     }

//     vector<vector<int>> findFarmland(vector<vector<int>>& land) {
//         m = land.size();
//         n = land[0].size();

//         for(int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if(land[i][j] == 1) {
//                     int r1 = i;
//                     int c1 = j;
//                     int r2 = -1;
//                     int c2 = -1;

//                     bfs(land, i, j, r2, c2);
//                     result.push_back({r1, c1, r2, c2});
//                 }
//             }
//         }

//         return result;
//     }
// };

// TC: O(m*n)
// SC: O(m*n)

//DFS
// class Solution {
// public:
//     int m;
//     int n;

//     vector<vector<int>> result;
//     vector<vector<int>> directions{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

//     void dfs(vector<vector<int>>& land, int i, int j, int& r2, int& c2) {
//         land[i][j] = 0;

//         r2 = max(r2, i);
//         c2 = max(c2, j);

//         for (auto &dir : directions) {
//             int nr = i + dir[0];
//             int nc = j + dir[1];

//             if(nr >= 0 && nr < m && nc >= 0 && nc < n && land[nr][nc] == 1) {
//                 dfs(land, nr, nc, r2, c2);
//             }
//         }
//     }

//     vector<vector<int>> findFarmland(vector<vector<int>>& land) {
//         m = land.size();
//         n = land[0].size();

//         for(int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if(land[i][j] == 1) {
//                     int r1 = i;
//                     int c1 = j;
//                     int r2 = -1;
//                     int c2 = -1;

//                     dfs(land, i, j, r2, c2);
//                     result.push_back({r1, c1, r2, c2});
//                 }
//             }
//         }

//         return result;
//     }
// };

//BFS
// class Solution {
// public:
//     int m;
//     int n;

//     vector<vector<int>> result;
//     vector<vector<int>> directions{{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

//     void bfs(vector<vector<int>>& land, int i, int j, int& r2, int& c2) {
//         queue<pair<int, int>> que;
//         que.push({i, j});

//         while(!que.empty()) {
//             pair<int, int> p = que.front();
//             que.pop();

//             r2 = max(r2, p.first);
//             c2 = max(c2, p.second);

//             for(auto &dir : directions) {
//                 int nr = p.first + dir[0];
//                 int nc = p.second + dir[1];

//                 if(nr >= 0 && nr < m && nc >= 0 && nc < n && land[nr][nc] == 1) {
//                     land[nr][nc] = 0;
//                     que.push({nr, nc});
//                 }
//             }
//         }
//     }

//     vector<vector<int>> findFarmland(vector<vector<int>>& land) {
//         m = land.size();
//         n = land[0].size();

//         for(int i = 0; i < m; i++) {
//             for (int j = 0; j < n; j++) {
//                 if(land[i][j] == 1) {
//                     int r1 = i;
//                     int c1 = j;
//                     int r2 = -1;
//                     int c2 = -1;

//                     bfs(land, i, j, r2, c2);
//                     result.push_back({r1, c1, r2, c2});
//                 }
//             }
//         }

//         return result;
//     }
// };
// TC: O(m * n)
// SC: O(1)

//Greedy Iterative Traversal
class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int m = land.size();
        int n = land[0].size();

        vector<vector<int>> result;

        for(int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if(land[i][j] == 0) continue;

                //find the right most column of the current group 
                int c1 = j;
                while(c1 < n && land[i][c1] == 1) {
                    c1++;
                }

                //find the bottom row of the current group 
                int r1 = i;
                while(r1 < m && land[r1][j] == 1) {
                    r1++;
                }

                c1 = c1 == 0 ? c1 : c1-1;
                r1 = r1 == 0 ? r1 : r1-1;

                result.push_back({i, j, r1, c1});

                //mark all the inbetween 1s to 0s
                for (int k = i; k <= r1; k++) {
                    for(int l = j; l <= c1; l++) {
                        land[k][l] = 0; //visited
                    }
                }
            }
        }

        return result;
    }
};

// TC: O(m * n)
// SC: O(1)