Floyd warshall Algorithm:
Given a graph of V vertices numbered from 0 to V-1. 
Find the shortest distances between every pair of vertices in a given edge-weighted directed graph. 
The graph is represented as an adjacency matrix of size n x n. 
Matrix[i][j] denotes the weight of the edge from i to j. 
If matrix[i][j]= -1, it means there is no edge from i to j.

Example 1:
Input: matrix = [[0, 2, -1, -1],[1, 0, 3, -1],[-1, -1, 0, 1],[3, 5, 4, 0]]
Output: [[0, 2, 5, 6], [1, 0, 3, 4], [4, 6, 0, 1], [3, 5, 4, 0]] 

Explanation: matrix[0][0] is storing the distance from vertex 0 to vertex 0, the distance from vertex 0 to vertex 1 is 2 and so on.

Example 2:
Input: matrix = [[0,25],[-1,0]]

Output: [[0, 25],[-1, 0]]
Explanation: The matrix already contains the shortest distance.


class Solution {
public:
    void shortestDistance(vector<vector<int>>& matrix) {
        int n = matrix.size();
        const int INF = 1e9;

        // Step 1: Preprocess the adjacency matrix
        // Replace -1 (no direct edge) with INF, and set self-distances to 0
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == -1) {
                    matrix[i][j] = INF;
                }
                if (i == j) {
                    matrix[i][j] = 0;
                }
            }
        }

        // Step 2: Core Floyd-Warshall DP transitions
        // Consider each vertex 'k' as an intermediate vertex between 'i' and 'j'
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // Only relax if both i -> k and k -> j are reachable
                    if (matrix[i][k] != INF && matrix[k][j] != INF) {
                        matrix[i][j] = min(matrix[i][j], matrix[i][k] + matrix[k][j]);
                    }
                }
            }
        }

        // Step 3: Detect negative weight cycles
        // A vertex having a negative distance to itself indicates a negative cycle
        for (int i = 0; i < n; i++) {
            if (matrix[i][i] < 0) {
                // Handle negative cycle if required by the problem
                return;
            }
        }

        // Step 4: Convert unreachable paths back to -1
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] == INF) {
                    matrix[i][j] = -1;
                }
            }
        }
    }
};

// TC: O(V^3)
// 3 nested loops each run V times (V = n is the number of vertices)
// The preprocessing and cleanup loop takes O(V^2) which is dominated by O(V^3)

// SC: O(1) aux space and O(V^2) total including the input matrix

Imp Points About Floyd Warshall Alog:
1. All-Pairs Shortest Path(APSP):
Unlike Dijkstra or Bellman-Ford (which computes single-source shortest paths)
Floyd-Warshall computes the shortest distance between every pair of vertices(i,j) in one run.

2. Dynamic Programming Core:
It is bottom-up DP algo where dist[i][j] at step k represents the shortest path from i to j 
using only vertices from {0, 1, ...., k} as intermediates:
    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])

3. Loop Order is Mandatory(k Must be Outermost):
Placing k inside the i or j loops break the DP state transition bcoz paths through intermediate vertex k 
would be computed using incomplete subproblems.

4. Handles Negative Edge Weights:
It works on both directed and undirected graphs and supports negative edge weights, provided 
there are no negative weight cycles.

5. Negative Cycle Detection:
After all V iterations, if matrix[i][i] is less than 0 for any vertex i, the graph contains 
a negative weight cycle reachable from i

6. Best for Small, Dense Graphs: 
Because of its O(V^3) runtime, it is practical only when V is roughly 400 - 500 or fewer.
For larger sparse graphs with non-negative weights, running Dijkstra from every vertex 
O(V * (V + E)logV) is much faster.
