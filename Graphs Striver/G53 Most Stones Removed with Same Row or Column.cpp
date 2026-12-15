//DSU
class Solution {
private:
    vector<int> parent;
    vector<int> rank;

    // Path Compression
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }
        return parent[i] = find(parent[i]);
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
        } else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        } else { // rank[x_parent] == rank[y_parent]
            parent[x_parent] = y_parent;
            rank[y_parent] += 1;
        }
    }

public:
    int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        int maxRow = 0;
        int maxCol = 0;

        // Step 1: Compute grid bounds before sizing DSU arrays
        for (const auto& it : stones) {
            maxRow = max(maxRow, it[0]);
            maxCol = max(maxCol, it[1]);
        }

        // Step 2: Allocate maxRow + maxCol + 2 nodes (0..maxRow for rows, maxRow+1..maxRow+maxCol+1 for cols)
        int totalNodes = maxRow + maxCol + 2;
        parent.resize(totalNodes);
        rank.assign(totalNodes, 0);
        for (int i = 0; i < totalNodes; i++) {
            parent[i] = i;
        }

        // Step 3: Union each stone's row node with its shifted column node
        unordered_map<int, int> stoneNodes;
        for (const auto& it : stones) {
            int nodeRow = it[0];
            int nodeCol = it[1] + maxRow + 1;
            unionSets(nodeRow, nodeCol);
            stoneNodes[nodeRow] = 1;
            stoneNodes[nodeCol] = 1;
        }

        // Step 4: Count connected components that contain stones
        int cnt = 0;
        for (const auto& it : stoneNodes) {
            if (find(it.first) == it.first) {
                cnt++;
            }
        }

        return n - cnt;
    }
};

// N = number of stones 
// R = maxRow 
// C = maxCol 

// TC: O(R + C + N * alpha(R + C)) which simplifies to O(N + R + C)
// finding maxRow and maxCol takes O(N)
// initializing parent and rank takes O(R + C)
// each of the N stones performs one unionSets call and 2 avg O(1) hash map insertions 
// the final loop iterates over atmost min(2N, R + C + 2) active nodes calling find in amortized O(alpha(R + C)) time each 

// SC: O(R + C)
// parent and rank each store R + C + 2 integers 
// stoneNodes holds at most min(2N, R + C + 2) keys which is bounded by O(R + C)