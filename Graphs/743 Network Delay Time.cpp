//Dijkstra's Algo
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        //stores {neighbor_node, edge_weight}
        vector<vector<pair<int, int>>> adj(n + 1);

        //directed graph
        for(const auto& vec : times) {
            adj[vec[0]].push_back({vec[1], vec[2]});
        }

        //min heap storing {shortest_time_so_far, node}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        //Track minimum time to reach each node from source k
        vector<int> result(n + 1, INT_MAX);

        //initialize source node k with 0 travel time 
        result[k] = 0;
        pq.push({0, k});

        while(!pq.empty()) {
            auto[d, node] = pq.top();
            pq.pop();

            //optimization: skip outdated entires if a shorter path was already found
            if (d > result[node]) continue;

            //Unpack in same order inserted: {adjNode, dist}
            for(const auto& [adjNode, dist]: adj[node]) {
                int newDist = d + dist;

                //Relax the edge if a faster path to adjNode is found
                if(newDist < result[adjNode]) {
                    result[adjNode] = newDist;
                    pq.push({newDist, adjNode});
                }
            }
        }

        int ans = INT_MIN;

        for(int i = 1; i <= n; i++) {
            ans = max(ans, result[i]);
        } 

        return ans == INT_MAX ? -1 : ans;

    }
};

// V = number of nodes 
// E = times.length(number of directed edges)

// TC: O(V + ElogV)
// building the adj list takes O(E) time 
// each edge can trigger at most one push into pq and each heap operation takes O(logE) time 
// since E <= V^2 logE = O(logV) giving O(ElogV) for Dijkstra's traversal 
// finding the max value in result takes O(V) time 

// SC: O(V + E)
// adj list uses O(V + E) memory to store V + 1 vectors and E directed edges 
// result distance array takes O(V) space pq holds atmost O(E) elements in worst case