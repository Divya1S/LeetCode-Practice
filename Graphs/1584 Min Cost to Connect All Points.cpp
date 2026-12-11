//Prim's Algorithm:
class Solution {
public:
    int PrimsAlgo(vector<vector<pair<int, int>>>& adj, int V) {
        //min-heap storing {edge_weight, node} 
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        vector<int> visited(V, 0);

        //start from point 0 with cost 0
        pq.push({0, 0});
        int sum = 0;

        while(!pq.empty()) {
            auto [wt, node] = pq.top();
            pq.pop();

            if (visited[node] == 1) continue;

            visited[node] = 1;
            sum += wt;

            //explore all neighbors of the current point 
            for (auto [adjNode, edW] : adj[node]) {
                if(!visited[adjNode]) {
                    pq.push({edW, adjNode});
                }
            }
        }

        return sum;

    }

    int minCostConnectPoints(vector<vector<int>>& points) {
        int V = points.size();

        vector<vector<pair<int, int>>> adj(V);

        for (int i = 0; i < V; i++) {
            for (int j = i+1; j < V; j++) {
                int x1 = points[i][0];
                int y1 = points[i][1];

                int x2 = points[j][0];
                int y2 = points[j][1];

                int d = abs(x1-x2) + abs(y1-y2);

                adj[i].push_back({j, d});
                adj[j].push_back({i, d});
            }
        }

        return PrimsAlgo(adj, V);
    }
};

Since every point connects to every other point, this is a complete graph with E = V(V-1)/2
= O(V^2) edges 

// TC: O(V^2logV)
// building the adj list takes O(V^2) time 
// prim's algo runs in O(ElogV) = O(V^2logV)

// SC: O(V^2)
// adj list stores V(V-1) entries and pq can hold up to V^2 pairs in worst case 