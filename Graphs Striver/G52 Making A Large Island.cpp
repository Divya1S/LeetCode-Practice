//DSU
class Solution {
private:
    vector<int> parent;
    vector<int> size;

    bool isValid(int nr, int nc, int n) {
        return nr >= 0 && nr < n && nc >= 0 && nc < n;
    }

    // Path Compression
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    // Union by Size
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        if (x_parent == y_parent) {
            return;
        }

        if (size[x_parent] < size[y_parent]) {
            parent[x_parent] = y_parent;
            size[y_parent] += size[x_parent];
        } else {
            parent[y_parent] = x_parent;
            size[x_parent] += size[y_parent];
        }
    }

public:
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        int totalNodes = n * n;
        parent.resize(totalNodes);
        size.assign(totalNodes, 1);
        for (int i = 0; i < totalNodes; i++) {
            parent[i] = i;
        }

        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, -1, 0, 1};

        // Step 1: Connect all existing land components
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < n; col++) {
                if (grid[row][col] == 0) continue;

                int nodeNum = row * n + col;
                for (int idx = 0; idx < 4; idx++) {
                    int nr = row + dr[idx];
                    int nc = col + dc[idx];

                    if (isValid(nr, nc, n) && grid[nr][nc] == 1) {
                        int adjNodeNum = nr * n + nc;
                        unionSets(nodeNum, adjNodeNum);
                    }
                }
            }
        }

        // Step 2: Try converting each water cell (0) to land (1)
        int mx = 0;
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < n; col++) {
                if (grid[row][col] == 1) continue;

                set<int> components;
                for (int idx = 0; idx < 4; idx++) {
                    int nr = row + dr[idx];
                    int nc = col + dc[idx];

                    if (isValid(nr, nc, n) && grid[nr][nc] == 1) {
                        components.insert(find(nr * n + nc));
                    }
                }

                int sizeTotal = 0;
                for (int root : components) {
                    sizeTotal += size[root];
                }
                mx = max(mx, sizeTotal + 1);
            }
        }

        // Step 3: Handle edge case where the grid contains all 1s
        for (int cellNum = 0; cellNum < totalNodes; cellNum++) {
            mx = max(mx, size[find(cellNum)]);
        }

        return mx;
    }
};

// n = n * n grid with total (n^2) cells

// TC: O(n^2 * alpha(n^2)) which is effectively O(n^2)
// parent and size takes O(n^2)
// step1: traverses all n^2 cells and checks 4 neighbors per land cell executing at most 4*n^2 unionSets calls in amortized O(alpha(n^2)) time each 
// step2: traverses all n^2 cells and for each water cell inspectes 4 neighbors and inserts at most 4 distinct components roots into components O((log4)) = O(1) per insertion 
// step3: performs n^2 find calls in O(n^2 * alpha(n^2))

// SC: O(n^2)
// parent and size vector each stores n^2 integers 
// components set stores at most 4 elements at a time, taking O(1) space