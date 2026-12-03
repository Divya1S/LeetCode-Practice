969. Print Shortest Path
// Given a weighted undirected graph having n vertices numbered from 1 to n and m edges describing there are edges, where edges[i]=[ai,bi,wi], representing an edge from vertex ai to bi with weight wi.

// Find the shortest path between the vertex 1 and the vertex n and if path does not exist then return a list consisting of only -1.

// If there exists a path, then return a list whose first element is the weight of the path and the remaining elements represent the shortest path from vertex 1 to vertex n.

// Note: On IDE only the total sum of weights will be shown as output. As there might be more than one path (The path will be validated through driver code and If wrong then output shown will be -2.).


//Dijkstra's Algorithm with Path reconstruction(Backtracking)
class Solution {
public:
    vector<int> shortestPath(int n, int m, vector<vector<int>> &edges) {
        vector<vector<pair<int, int>>> adj(n + 1);
        
        for (const auto &edge : edges) {
            adj[edge[0]].push_back({edge[1], edge[2]});
            adj[edge[1]].push_back({edge[0], edge[2]});
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        vector<int> dist(n + 1, 1e9);
        vector<int> parent(n + 1);
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }

        dist[1] = 0;
        pq.push({0, 1});

        while (!pq.empty()) {
            auto it = pq.top();
            int dis = it.first;
            int node = it.second;
            pq.pop();

            if (dis > dist[node]) continue;

            for (const auto &neighbor : adj[node]) {
                int adjNode = neighbor.first;
                int edW = neighbor.second;
                if (dis + edW < dist[adjNode]) {
                    dist[adjNode] = dis + edW;
                    pq.push({dist[adjNode], adjNode});
                    parent[adjNode] = node;
                }
            }
        }

        if (dist[n] == 1e9) {
            return {-1};
        }

        vector<int> path;
        int node = n;
        while (parent[node] != node) {
            path.push_back(node);
            node = parent[node];
        }
        path.push_back(1);
        path.push_back(dist[n]);

        reverse(path.begin(), path.end());
        return path;
    }
};

TC: O((n + m)logn) or O(mlogn) for connected graphs 
building the adj list takes O(m)
each edge can trigger at most one push into the priority queue and each push/pop takes O(logn) time giving O((n+m)logn)
Reconstructing and reversing the path takes O(n)

SC: O(n + m)
adj list stores 2m entires 
dist, parent and path array takes O(n) each
priority queue holds atmost O(m) elements in worst case 

// The method used here is Dijkstra's Algorithm (paired with path reconstruction).

// Dijkstra's Algorithm: Greedily finds the shortest distance from a single source (1) to all other vertices in a graph with non-negative edge weights, 
// using a min-heap (priority_queue) to always expand the closest node next.

// Path Reconstruction (Backtracking): Records each node's predecessor in the parent array whenever a shorter path is found, 
// then traces backward from n to 1 and reverses the list to produce the actual path.