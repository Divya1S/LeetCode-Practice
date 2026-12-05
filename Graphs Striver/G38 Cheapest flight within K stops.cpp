//Modified BFS (a level by level BFS ordered by the number of flightsTaken rather than cost)
class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        //create adj list
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& f : flights) {
            adj[f[0]].push_back({f[1], f[2]});
            //adj[0].push_back({1, 100}); //from city 0 we can travel to city 1 by paying 100 for flight ticket
            //f[0] = 0; starting city 
            //f[1] = 1; destination city 
            //f[2] = 100; ticket price
            //So this adds the destination and ticket price to the adj list of starting city
        }

        //{flightsTaken, node, cost}
        queue<tuple<int, int, int>> q; //{flights taken, current city = src (city 0), total cost}
        q.push({0, src, 0}); //so our queue contains {0, 0, 0}

        vector<int> dist(n, 1e9);
        dist[src] = 0; //we explicitly set starting city's cost to zero
        
        //exploring the flights
        while(!q.empty()) {
            auto [flightsTaken, node, cost] = q.front();
            q.pop();

            if(flightsTaken > k) continue; //if we are allowed 1 intermediate stop (source -> Intermediate City -> Destination) we are taking 2 flights 

            //explore all the neighboring cities
            //adjNode = Neighboring city 
            //edW = price of the flight to neighboring city
            //cost = money spent to reach the current city
            //dist[adjNode] = cheapest cost we currently know to reach neighboring city
            for(const auto& [adjNode, edW] : adj[node]) {
                if(cost + edW < dist[adjNode]) {
                    dist[adjNode] = cost + edW;
                    //push the new route in the queue
                    q.push({flightsTaken + 1, adjNode, cost + edW});
                }
            }
        }

        if(dist[dst] == 1e9) return -1;
        return dist[dst];
    }
};

// V = n(number of cities) 
// E = flights.size() (number of flights)
// K = k(maximum flightsTaken)

// TC: O(V + E * K)
// building the adjacency list takes O(V + E)
// the bfs runs at most K + 1 levels (from flightsTaken = 0 to k)
// at each level every edge can be relaxed at most once, resulting in O(E * K) operations in worst case 

// SC: O(V + E * K)
// the adj list takes O(V + E) space and dist array takes O(V)
// because dist is updated in-place a node can be pushed into the queue multiple times within the same level if a cheaper path is found bounding the queue size by O(E * K) in worst case