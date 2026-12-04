//Modified BFS (a level by level BFS ordered by the number of stops rather than cost)
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& f : flights) {
            adj[f[0]].push_back({f[1], f[2]});
        }

        //{stops, node, cost}
        queue<tuple<int, int, int>> q;
        q.push({0, src, 0});

        vector<int> dist(n, 1e9);
        dist[src] = 0;
        
        while(!q.empty()) {
            auto [stops, node, cost] = q.front();
            q.pop();

            if(stops > k) continue;

            for(const auto& [adjNode, edW] : adj[node]) {
                if(cost + edW < dist[adjNode]) {
                    dist[adjNode] = cost + edW;
                    q.push({stops + 1, adjNode, cost + edW});
                }
            }
        }

        if(dist[dst] == 1e9) return -1;
        return dist[dst];
    }
};

// V = n(number of cities) 
// E = flights.size() (number of flights)
// K = k(maximum stops)

// TC: O(V + E * K)
// building the adjacency list takes O(V + E)
// the bfs runs at most K + 1 levels (from stops = 0 to k)
// at each level every edge can be relaxed at most once, resulting in O(E * K) operations in worst case 

// SC: O(V + E * K)
// the adj list takes O(V + E) space and dist array takes O(V)
// because dist is updated in-place a node can be pushed into the queue multiple times within the same level if a cheaper path is found bounding the queue size by O(E * K) in worst case