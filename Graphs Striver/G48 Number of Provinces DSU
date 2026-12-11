//DFS:
// class Solution {
//     int n;
//     void dfs(vector<vector<int>>& isConnected, int u, vector<bool>& visited) {
//         visited[u] = true;

//         //visit neighbors 
//         //Find neighbors
//         for (int v = 0; v < n; v++) {
//             if(!visited[v] && isConnected[u][v] == 1) {
//                 dfs(isConnected, v, visited);
//             }
//         }
//     }
// public:
//     int findCircleNum(vector<vector<int>>& isConnected) {
//         n = isConnected.size();

//         vector<bool> visited(n, false);
//         int count = 0;

//         for (int i = 0; i < n; i++) {
//             if (!visited[i]) {
//                 dfs(isConnected, i, visited);
//                 count++;
//             }
//         }

//         return count;
//     }
// };

// TC: O(N^2) N is num of nodes 
// Matrix Traversal: Even though I removed the adj list the dfs function still checks every possible connection 
// Bcoz the visited arr ensures each of the N nodes is processed by the dfs function exactly once and for each node it iterates through all N potential neighbors for (int v = 0; v < n; v++) the total number of checks performed across all recursive calls is N*N = N^2

// SC: O(N)
// Visited arr: stores boolean values 
// recursion stack: in worst case all nodes are connected in a single straight line the dfs recursive func will call itself n times
// by operating directly on the provided isConnected matrix instead of building a seperate unordered_map adj list we successfully eliminate the O(N^2) aux space

//DSU
class Solution {
public:
    vector<int> parent;
    vector<int> rank;
    //Path Compression
    int find(int i) {

        if (i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]); //path compression
    }

    //Union by Rank
    void unionSets(int x, int y) {

        int x_parent = find(x);

        int y_parent = find(y);

        if (x_parent == y_parent) {
            return;
        }

        if(rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if(rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        }
        else { //rank[x_parent] == rank[y_parent]
            parent[x_parent] = y_parent;
            rank[y_parent] += 1;
        }
    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n = isConnected.size();

        parent.resize(n);
        rank.assign(n, 0);

        //initially every city is its own parent(n seperate provinces) 
        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        //Only check upper triangle (j > i) since the matrix is symmetric and isConnected[i][i] == 1
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (isConnected[i][j] == 1) {
                    unionSets(i, j);
                }
            }
        }

        //Count how many cities are still roots of their own set 
        int count = 0;
        for (int i = 0; i < n; i++) {
            if(parent[i] == i) {
                count++;
            }
        }

        return count;
    }
};

// TC: O(N^2 * alpha(N)) = O(N^2) 
// checking upper triangle scans N(N-1)/2 pairs, and each unionSets call runs in near O(1) amortized time 

// SC: O(N)
// parent and rank arrays

// Note:
// j = i + 1 
// coz isConnected[i][j] == isConnected[j][i] and isConnected[i][i] == 1, starting j at i + 1 skips self-loops and avoids calling unionSets twice for the same edge.