class Solution {
  public:
    vector<int> shortestPath(vector<vector<int>>& edges, int N, int M) {
        vector<vector<int>> adj(N);
        for (const auto& it : edges) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        int src = 0;
        vector<int> dist(N, 1e9);
        dist[src] = 0;

        queue<int> q;
        q.push(src);

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            for (auto it : adj[node]) {
                if (dist[node] + 1 < dist[it]) {
                    dist[it] = 1 + dist[node];
                    q.push(it);
                }
            }
        }

        vector<int> ans(N, -1);
        for (int i = 0; i < N; i++) {
            if (dist[i] != 1e9) {
                ans[i] = dist[i];
            }
        }

        return ans;
    }
};

// N = Vertices 
// M = Edges 

// TC: O(N + M)
// Build adj list: O(M) to iterate through all M edges and add each undirected edge twice 
// Initialization and result array: O(N) to initialize a dist and O(N) to populate ans 
// BFS traversal: O(N + 2M) ~ O(N + M) each node is pushed into the queue at most once and every edge is checked atmost twice once from each endpoint

// SC: O(N + M)
// adj list: O(N + M) to store N lists and 2M edge entires 