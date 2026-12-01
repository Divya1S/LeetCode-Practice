//Using Priority Queue
class Solution {
public:
    vector<int> dijkstra(int V, vector<vector<int>>& edges, int S) {
        // 1. Build adjacency list from edges (undirected graph: {u, v, weight})
        vector<vector<pair<int, int>>> adj(V);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w}); 
        }

        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        vector<int> dist(V, 1e9);
        dist[S] = 0;
        pq.push({0, S});

        while (!pq.empty()) {
            int dis = pq.top().first;
            int node = pq.top().second;
            pq.pop();

            if (dis > dist[node]) continue;

            for (const auto& it : adj[node]) {
                int adjNode = it.first;
                int edgeWeight = it.second;

                if (dis + edgeWeight < dist[adjNode]) {
                    dist[adjNode] = dis + edgeWeight;
                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};

// V = Number of vertices 
// E = Number of edges 

// TC: O((V + E) logV) or O(ElogV) (if the graph is guaranteed to be connected)
// building the adj list: initializing adj takes O(V) and inserting all undirected edges takes O(E) total of O(V + E)
// priority queue operations:
// lazy deletion(if (dis > dist[node]) continue): this check ensures that each vertex's adj list is only traversed once 
// edge relaxations: across the entire while loop. every edge is inspected at most twice (once from each endpoint)
// each relaxation can push a new pair into priority queue resulting in at most O(E) pushes and O(E) pops 
// heap cost: each push and pop on binary heap of size upto E takes O(logE) time 

// SC: O(V + E)
// Adj List: stores V vectors and 2E edge pairs ~ O(V + E)
// Distance array: stores one integer per vertex = O(V)
// Priority Queue: becoz cpp pq does not support a decrease key operation, outdated distance pairs remain in the heap until popped.
// In worst case pq can hold up to O(E) entries

1. Why can't Dijkstra's algo be used with negative edge weights?
Dijkstra's algo assumes that all edge weights are non-negative (greater than or equal to 0)
It's greedy approach works like this:
a. It always processes the node with the smallest currently known distance.
b. With non-negative edge weights, once a node is processed at its minimum distance, we know that no other path can make that distance smaller.
c. Therefore, we can consider that node's shortest distance finalized 
The negative weights breaks Dijkstra's greedy assumption.

2. Why can't Dijkstra's algo handle negative cycles?
A negative cycle is a cycle in which the sum of all edge weights in negative.
What happens in cycle is say every time we travel around the cycle out total distance decreases by 2
For eg:
First traversal: distance = -2
Second traversal: distance = -4
Third traversal: distance = -6
Fourth traversal: distance = -8

We can keep repeating the cycle and make this distance smaller forever.
Therefore, there is no finite shortest path for a node that can be reached by repeatedly following a reachable negative cycle.

3. Why do we use a Priority Queue instead of a Simple Queue?
we use a min-heap pq because we want to process the node having the smallest distance first.

4. Why not use a simple queue?
A normal queue follows FIFO (First In, First Out)
It processes elements in the order they were inserted regardless of their distances.
eg: It will process {10, A} (distance, node) first even though {2, C} has the smallest distance 
This can cause us to process nodes in an inefficient order and revisit them multiple times when shorter distances are discovered.

A simple queue with repeated relaxation can still find shortest paths in graphs without negative cycles,
but it may need significantly more processing.

5. Why is Priority Queue preferred?
a. It always gives us the node with the smallest tentative distance 
b. It allows Dijkstra to use its greedy approach efficiently.
c. With non-negative weights, when a node is removed from the min-heap with its current shortest distance,
that distance is finalized.
d. It avoids much of the unnecessary repeated processing that can happen with a simple FIFO queue.

Notes:
Dijkstra's Algorithm
- Works with non-negative edge weights only.
- Does not guarantee correct results with negative edge weights.
- Cannot produce finite shortest distances for nodes affected by a reachable negative cycle.
- Use Bellman-Ford when negative edge weights are present.
- Use a min-heap priority queue to always process the node with the smallest tentative distance.
- A normal FIFO queue does not prioritize smaller distances.
- Priority Queue helps make Dijkstra efficient.

What happens when the graph is dense?
For a dense graph: 
E = O(V^2)

Substitue this into Dijkstra's complexity:
= O((V + E) logV)
= O((V + V^2) logV)
Since V^2 dominates V:
O(V^2 logV)
final complexity for dense graph:
O(V^2 logV)

Can we do better for dense graphs?
Yes
When a graph is dense, we can implement Dijkstra using:
(Adjacency matix + Linear Search)
An adjacency matrix 
A simple array to find the unprocessed vertex with smallest distance 
Finding the minimum-distance vertex takes O(V) and we do this for V vertices 
Therefore:
O(V * V) = O(V ^2)


