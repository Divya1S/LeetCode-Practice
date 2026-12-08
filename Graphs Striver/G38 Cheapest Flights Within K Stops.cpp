//Modified Dijkstra's Algorithm(Shortest Path with Dynamic Programming/Path counting using Min-Heap)
class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        constexpr int MOD = 1e9 + 7;

        //adj list: adj[u] = {v, weight}
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& road : roads) {
            int u = road[0];
            int v = road[1];
            int w = road[2];
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }

        //min-heap storing {distance, node}
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n, 0);

        dist[0] = 0;
        ways[0] = 1;
        pq.push({0, 0});

        while(!pq.empty()) {
            auto[dis, node] = pq.top();
            pq.pop();

            //Skip stale entries 
            if (dis > dist[node]) continue;

            for (const auto& [adjNode, edW] : adj[node]) {
                // int adjNode = it.first;
                // int edW = it.second;

                long long newDist = dis + edW;

                if (newDist < dist[adjNode]) {
                    dist[adjNode] = newDist;
                    pq.push({newDist, adjNode});
                    ways[adjNode] = ways[node];
                }
                else if (newDist == dist[adjNode]) {
                    ways[adjNode] = (ways[adjNode] + ways[node]) % MOD;
                }
            }
        }

        return ways[n-1];
    }
};

// V = n (number of nodes) E = roads.size() (number of edges)

// TC: O((V + E)logV) or O(VlogV + ElogV)
// building the adj list takes O(V + E)
// each edge triggers at most one heap insertion resulting in O(E) pq operations at O(logV)

// SC: O(V + E)
// adj list uses O(V + E)
// dist and ways arrays use O(V)
// pq holds up to O(E) entries in worst case 