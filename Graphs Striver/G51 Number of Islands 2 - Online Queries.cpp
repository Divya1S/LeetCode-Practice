Problem Statement: Number of Islands 2 (Online Queries)
You are given 2 integers n and m representing the dimensions of an n * m grid initially 
filled entirely with water (0). You are also given a list of k operations operators, where 
each operation [row, col] converts the water cell at (row, col) into land (1)

An island is a group of land cells connected 4-directionally (horizontally or vertically).
If an operation targets a cell that is already land, the grid does not change.

Return an integer array ans of size k, where ans[i] is the total number of islands present 
in the grid immediately after performing the i-th operation.

Eg 1: 
n = 4, m = 5
operators= [[1, 1], [0, 1], [3, 4], [3, 4]]
output: 
[1, 1, 2, 2]
steps:
[1,1] becomes land -> 1 island 
[0, 1] becomes land and connects to (1, 1) -> 1 island 
[3, 3] becomes land (isolated) -> 2 island 
[3, 4] becomes land and connects to (3,3) -> 2 islands 

Eg2: (Merging Islands & Duplicate Query)
n = 3, m = 3
operators = [[0, 0], [0, 2], [0, 1], [0, 1], [1, 1]]
output:
[1, 2, 1, 1, 1]
steps:
[0, 0] becomes land → 1 island.
[0, 2] becomes land (not adjacent to (0, 0)) → 2 islands.
[0, 1] becomes land and bridges (0, 0) and (0, 2), merging both islands into one → 1 island.
[0, 1] is already land; no change → 1 island.
[1, 1] becomes land and connects to (0, 1) → 1 island.

//DSU 
class Solution {
private:
    vector<int> parent;
    vector<int> rank;

    bool isValid(int nr, int nc, int n, int m) {
        return nr >= 0 && nr < n && nc >= 0 && nc < m;
    }

    //Path Compression 
    int find(int i) {
        if (i == parent) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    //Union by Rank 
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        if(x_parent == y_parent) {
            return;
        }

        if(rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if (rank[y_parent] > rank[x_parent]) {
            parent[x_parent] = y_parent;
        }
        else { // rank is same 
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }

public: 
    vector<int> numOfIslands(int n, int m, vector<vector<int>> &operators) {
        int totalNodes = n * m;
        parent.resize(totalNodes);
        rank.assign(totalNodes, 0);

        for (int i = 0; i < totalNodes; i++) {
            parent[i] = i;
        }

        vector<vector<int>> vis(n, vector<int>(m, 0));
        int cnt = 0;
        vector<int> ans;

        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};

        for (const auto &it : operators) {
            int row = it[0];
            int col = it[1];

            if(vis[row][col] == 1) {
                ans.push_back(cnt);
                continue;
            }

            vis[row][col] = 1;
            cnt++;

            int nodeNum = row * m + col;

            for (int idx = 0; idx < 4; idx++) {
                int nr = row + dr[idx];
                int nc = col + dc[idx];

                if(isValid(nr, nc, n, m) && vis[nr][nc] == 1) {
                    int adjNodeNum = nr * m + nc;

                    if(find(nodeNum) != find(adjNodeNum)) {
                        cnt--;
                        unionSets(nodeNum, adjNodeNum);
                    }
                }
            }

            ans.push_back(cnt);
        }

        return ans;
    }
};

// Q = num of queries (operators.size())
// n * m = total num of cells in the grid 

// TC: O(n * m + Q * alpha(n * m))
// parent, rank, vis takes O(n * m)
// each query checks 4 neighbors performing O(1) find and unionSets calls 
// with path compression and union by rank each DSU op takes amortized O(alpha(n * m)) time effectively constant 

// SC: O(n * m)
// parent rank vis each store n * m plus O(Q) for ans array 