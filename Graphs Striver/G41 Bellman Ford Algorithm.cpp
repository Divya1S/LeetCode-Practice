Bellman Ford Problem Statement:
Given a weighted and directed graph of V vertices and E edges.
An edge is represented as [ai, bi, wi] meaning there is directed edge from ai to bi having weight wi.
Find the shortest distance of all the vertices from the source vertex S.
If a vertex cannot be reached from the S then mark the distance as 10^9
If the graph contains a negative cycle then return -1 in a list.


//Bellman Ford Algorithm
class Solution {
public:
	vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {
        const int INF = 1e9;

        //Initialize distances from source S to all vertices as INF
        vector<int> dist(V, INF);
        dist[S] = 0;

        //Relax all edges (V - 1) times 
        //A shortest path in a graph with V vertices can have at most (V - 1) edges
        for (int i = 0; i < V - 1; i++) {
            bool updated = false;

            for (const auto& edge: edges) {
                int u = edge[0];
                int v = edge[1];
                int wt = edge[2];

                //Relax the edge if u is reachable and a shorter path to v is found 
                if(dist[u] != INF && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                    updated = true;
                }
            }

            //Early exit: if no edge was relaxed in this pass, shortest paths are finalized
            if (!updated) {
                return dist;
            }
        }

        //V-th relaxation to detect negative weight cycles 
        //If any distance can still be reduced, a negative cycle exists 
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int wt = edge[2];

            if(dist[u] != INF && dist[u] + wt < dist[v]) {
                return {-1};
            }
        }

        return dist;
	}
};

TC: O(V * E)
The outer loop runs V-1 times and the inner loop iterates over all E edges O((V -1)*E). 
The negative-cycle check takes an additional O(E) giving O(V * E) overall 

SC: O(V)
only dist array of size V is used 

Key Points to Remember:

1. Handles negative edge weights:
Unlike Dijkstra's algo, bellman_ford computes accurate shortest paths even when edges have negative weights.

2. Detects negative weight cycles:
A negative cycle is a closed loop whose total edge weight sum is less than 0, allowing 
path costs to decrease indefinitely. If any edge can still be relaxed on the V-th pass, 
that means a negative cycle exists.

3. Why exactly V - 1 iterations?
Any shortest path without cycles in a graph of V vertices visits at most V vertices, meaning 
it contains at most V - 1 edges. In worst case when edges are listed in reverse order of 
the shortest path, each full pass settles at least one more edge away from the source S.
(bellman_ford, one iteration means going through all the edges once and trying to update the shortest distances)
Because the edges are processed in an unfavorable order, each iteration discovers only one more vertex along the path 
Easy Way to Remember:
If there are 5 vertices, the longest simple path can have 4 edges. 
So Bellman-Ford needs at most 4 iterations.

4. Directed graphs only(by default):
If you are given undirected graph, convert each undirected edge (u, v, wt) into two directed edges:
(u, v, wt) and (v, u, wt). 
Note that any single negative edge in an undirected graph immediately forms a negative cycle.

5. Edge order does not matter:
You do not need to build an adjacency list or sort the edges; iterating directly over the edge list works regradless of order 

6. Early-exit optimization:
Tracking a boolean updated flag lets the algo terminate as soon as a iteration produces no changes.
If no edge relaxes in iteration k, no further relaxations are possible, so you can return dist immediately
without running the remaining passes or the cycle check