Critical Connections in a Network 

Core Idea: 
In undirected edge(u, v) is a bridge (critical connection) if and only if it is not part of any cycle.
During DFS we track each node's discovery timestamp (disc) and the earliest timestamp reachable from its subtree (low)
If a child v cannot reach u or any ancestor of u via a back-edge (low[v] is strictly greater than disc[u]) 
removing (u, v) diconnects the graph. 

//Tarjan's Bridge-Finding Algorithm 
//Technique: DFS + Discovery Time and Low-Link Arrays 
/*
* Key Condition:
 *   For a tree edge (u -> v), it is a critical connection (bridge) if:
 *   low[v] > disc[u]
 *   (Meaning v's subtree has no back-edge to u or any ancestor of u.)
 */
class Solution {
private:
    int timer = 0;

    void dfs(int u, int parent, const vector<vector<int>>& adj, vector<int>& disc, vector<int>& low, vector<vector<int>>& bridges) {
        //Initialize discovery time and lowest reachable discovery time 
        disc[u] = low[u] = timer++;

        for (int v : adj[u]) {
            //skip the edge leading directly back to the parent node 
            if (v == parent) {
                continue;
            }

            if(disc[v] == -1) {
                //case 1: v is unvisited (Tree Edge)
                dfs(v, u, adj, disc, low, bridges);

                //propagate the lowest reachable ancestor back up to u
                low[u] = min(low[u], low[v]);

                //if v cannot reach u or any ancestor of u (u,v) is a bridge
                if(low[v] > disc[u]) {
                    bridges.push_back({u, v});
                }
            }
            else {
                //case 2: v is already visited and not parent (Back Edge)
                //Update low[u] using v's discovery time 
                low[u] = min(low[u], disc[v]);
            }
        }
    }
    
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        //build the undirected adjacency list 
        vector<vector<int>> adj(n);
        for (const auto& edge: connections) {
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        //initialize tracking arrays 
        //disc[i]: timpstamp when node i was first visited(-1 means unvisited)
        //low[i]: earliest discovery time reachable from node i's subtree 
        vector<int> disc(n, -1);
        vector<int> low(n, -1);
        vector<vector<int>> bridges;

        //run dfs (loop handles disconnected components safely though the graph is connected)
        for (int i = 0; i < n; i++) {
            if(disc[i] == -1) {
                dfs(i, -1, adj, disc, low, bridges);
            }
        }

        return bridges;
    }
};

// V = n(number of servers)
// E = connections.length (number of connections)

// TC: O(V + E)
// building the adj list iteraties over all edges once: O(E)
// the dfs visits each vertex once and traverses each undirected edge 
// twice (once from each endpoint): O(V + E)

// SC: O(V + E)
// adj list: stores 2E integers across V vectors taking O(V + E)
// tracking arrays: disc, low takes O(V) space 
// recursion start: in worst case (a single linear chain of servers) the DFS call 
// stack reaches depth O(V)
