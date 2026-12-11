Problem Statement: Minimum Spanning Tree (MST)
Given a weighted, undirected, and connected graph with V vertices (numbered 0 to V-1) and E edges
find the sum of the weights of the edges in its Minimum Spanning Tree (MST)

A spanning tree is a subgraph that connects all V vertices using exactly V - 1 edges without forming any cycle.
The MST is the spanning tree with the smallest possible total edge weight

Input:
V: Total number of vertices 
adj[]: An adj list where adj[u] contains pairs {v, weight}, representing an undirected edge 
between vertex u and v with the given weight.

Output:
An integer representing the total weight of the MST 

// Prim's Algorithm to find the sum of edge weights in a Minimum Spanning Tree (MST)
class Solution {
public:
    int primsAlgo(int V, vector<vector<int>> adj[]) {
        // Min-heap storing {edge_weight, node} so the smallest weight edge is always on top
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        // Tracks which vertices have already been included in the MST
        vector<int> visited(V, 0);

        // Start from vertex 0 with an initial edge weight of 0
        pq.push({0, 0});
        int sum = 0;

        while (!pq.empty()) {
            // Extract the vertex with the minimum edge weight connecting it to the current MST
            auto [wt, node] = pq.top();
            pq.pop();

            // Skip if this vertex is already part of the MST (avoids cycles)
            if (visited[node] == 1) continue;

            // Mark the vertex as included in the MST and add its edge weight to the total
            visited[node] = 1;
            sum += wt;

            // Explore all adjacent vertices of the newly added node
            for (auto& it : adj[node]) {
                int adjNode = it[0]; // Neighbor vertex
                int edW = it[1];     // Weight of the edge to the neighbor

                // Push unvisited neighbors into the min-heap for future consideration
                if (!visited[adjNode]) {
                    pq.push({edW, adjNode});
                }
            }
        }

        // Return the total weight of the Minimum Spanning Tree
        return sum;
    }
};

TC: O(ElogE) which simplifies to O(ElogV)
every edge can be pushed into the pq atmost once per direction O(E)
each push and pop operation on min-heap takes O(logE) time 
since the simple graph has atmost E <= V^2 edges. this makes O(ElogE) equivalent to O(ElogV)

SC: O(V + E)
visited arr uses O(V) space 
pq can hold up to O(E) entries in the worst case coz duplicate nodes with different weights 
may be pushed before a node is finalaized