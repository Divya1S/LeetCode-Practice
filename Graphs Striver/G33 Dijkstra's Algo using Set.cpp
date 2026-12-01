// Using Set
class Solution {
public:
    vector<int> dijkstra(int V, vector<vector<int>>& edges, int S) {
        
        //build adjacency list for an undirected, weighted graph 
        //adj[u] stores pairs of {neighbor_node, edge_weight}
        vector<vector<pair<int, int>>> adj(V);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            int w = edge[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        
        //set stores {distance, node} in ascending order of distance 
        //using set allows us to remove outdated entries for a node
        set<pair<int, int>> st;

        //initialize distances to all vertices as infinity (1e9)
        vector<int> dist(V, 1e9);
        
        //start from the source node S with a distance of 0
        st.insert({0, S});
        dist[S] = 0;

        while (!st.empty()) {
            //extract the node with the smallest known distance
            auto it = *(st.begin());
            int node = it.second;
            int dis = it.first;
            st.erase(it);
            
            //explore all neighbors of the current node
            for (const auto& neighbor : adj[node]) {
                int adjNode = neighbor.first;
                int edgeW = neighbor.second;

                //relaxation step: check if the shorter path to adjNode exists via node
                if (dis + edgeW < dist[adjNode]) {
                    //if adjNode was prevoiusly reached with a larger distance
                    //remove the outdated entry from the set to avoid redundant work
                    if (dist[adjNode] != 1e9) {
                        st.erase({dist[adjNode], adjNode});
                    }

                    //update the shorter distance and insert the new pair into the set
                    dist[adjNode] = dis + edgeW;
                    st.insert({dist[adjNode], adjNode});
                }
            }
        }
        //return the shortest distances from source S to all vertices
        return dist;
    }
};

// V = num of vertices 
// E = num of edges 

// TC: O((V + E) logV)
// building the adj list: O(V + E) to initialize adj and insert all undirected edges 
// set extractions: each vertex is popped from st at most once taking O(logV) per extraction for a total of O(VlogV)
// edge relaxations: each undirected graph edge is examined atmost twice 
// each relaxation performs atmost one erase and one insert on st 
// bacause outdated entries are erased st never holds more than V elements so each operation takes O(logV) 
// totaling to O(ElogV)

// SC: O(V + E)
// Adj List: O(V + 2E) to store all vertices and undirected edges 
// Distance array: O(V)
// Set: O(V) 