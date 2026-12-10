//Floyd-Warshall Algorithm (Dynamic Programming for All Pairs Shortest Path)
// class Solution {
// public:
//     int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
//         //adj matrix to store shortest distances between all pairs of cities
//         vector<vector<int>> dist(n, vector<int> (n, INT_MAX));

//         //populate initial distances for bidirectional weighted edges
//         //edge 3 values {city1, city2, distance}
//         //eg: edge = {0, 1, 3}
//         for (const auto& edge : edges) {
//             //eg: dist[0][1] = 3
//             //means distance from city 0 to city 1 is 3
//             dist[edge[0]][edge[1]] = edge[2];
//             //eg: dist[1][0] = 3
//             //means distance from city 1 to city 0 is 3
//             dist[edge[1]][edge[0]] = edge[2];
//         }

//         //distance from any city to itself is 0
//         for (int i = 0; i < n; i++) {
//             dist[i][i] = 0;
//         }
        
//         //Floyd-Warshall: checks whether traveling through city k gives us a shorter distance from i to j
//         //k: intermediate city we are currently considering 
//         //i: starting city 
//         //j : destination city 
//         //intermediate city: is the one we pass through to travel from one city to another
//         for (int k = 0; k < n; k++) {
//             for (int i = 0; i < n; i++) {
//                 for (int j = 0; j < n; j++) {
//                     //skip if either path is unreachable
//                     if(dist[i][k] == INT_MAX || dist[k][j] == INT_MAX) {
//                         continue;
//                     }
//                     //it compares 2 possiblities:
//                     //1. shortest distance we already know from city i to city j
//                     //2. the distance from city i to city j when we travel through city k
//                     //we always keep the min distance
//                     dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
//                 }
//             }
//         }

//         //stores the smallest number of reachable cities that we have found so far
//         int minReachable = n;
//         //this stores the city number that currently has fewest reachable neighbors
//         int cityNum = -1; 

//         //visit every city
//         for (int city = 0; city < n; city++) {
//             int count = 0; //reachable count
            
//             //check every other city
//             for (int adjCity = 0; adjCity < n; adjCity++) {
//                 //we don't count city itself as its own neighbor && if check if shortest distance to other city is less than or equal to allowed threshold
//                 if(city != adjCity && dist[city][adjCity] <= distanceThreshold) {
//                     count++;
//                 }
//             }

//             //This checks whether the current city has fewer or an equal number of reachable neighbors compared to the best city found so far.
//             //Use <= so ties automatically favor the city with the greater index
//             if(count <= minReachable) {
//                 minReachable = count;
//                 cityNum = city;
//             }
//         }

//         //we return city number that has smallest number of reachable neighboring cities
//         return cityNum;
//     }
// };

// TC: O(n^3)
// initializing the 'dist' matrix takes O(n^2)
// loading edges takes O(E) and the triple nested Floyd Warshall loop runs n * n * n = n^3 iterations 

// SC: O(n^2)
// storing n * n dist adj matrix requires O(n^2) aux space

//Dijkstra's Algorithm:
// Running Dijkstra's algorithm once from each city solves the all-pair shortest path problem using an adj list and a min-heap with an added optimization to stop exploring paths once they exceed distanceThreshold
class Solution {
private:
    int countReachable(int start, int n, const vector<vector<pair<int, int>>>& adj, int threshold) {

        //distance arr stores the shortest known distance from our starting city to every other city
        vector<int> dist(n, INT_MAX);
        dist[start] = 0; //dist from starting city to itself is 0

        //Min-heap storing {distance, city}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, start});

        //this stores how many other cities we can reach within the threshold
        int reachable = 0;

        while(!pq.empty()) {
            //get the city with smallest distance
            auto [d, u] = pq.top();
            pq.pop();

            //skip stale entries with outdated distances 
            if (d > dist[u]) continue;

            //early exit: all remaining nodes in the min-heap exceed the threshold 
            if (d > threshold) break;

            //count reachable city and do not count starting city as it own neighbor
            if (u != start) reachable++;

            //exploring the neighboring cities
            for (const auto& [v, weight] : adj[u]) {
                //calculate new distance
                int nextDist = d + weight;

                //only relax and push if within the distance threshold(that is we found a shorter path)
                if (nextDist < dist[v] && nextDist <= threshold) {
                    dist[v] = nextDist;
                    pq.push({nextDist, v});
                }
            }
        }

        return reachable;
    }

public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        //build adj list: adj[u] stores {neighbor, weight} 
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back({edge[1], edge[2]});
            adj[edge[1]].push_back({edge[0], edge[2]});
        }

        int minReachable = n;
        int cityNum = -1;

        //Run Dijkstra from every city as the source 
        for (int start = 0; start < n; start++) {
            int count = countReachable(start, n, adj, distanceThreshold);

            //use <= so ties favor the city with the greater index 
            if(count <= minReachable) {
                minReachable = count;
                cityNum = start;
            }
        }

        return cityNum;
    }
};

// V = n(number of cities)
// E = edges.size()(number of edges)

// TC: O(V^2 + V * ElogV) or (V^3 logV) in a dense graph where E = O(V^2)
// building adj takes O(V + E)
// 'countReachable' Dijkstra's algo:
// initializing dist takes O(V)
// bcoz pq does not support decrease-key relaxing an edge can push duplicate entries for the same node into the heap in worst case up to O(E) entries 
// each heap operation takes O(logE) time in simple graph E = (V(V-1)/2), so logE = O(logV^2) = O(logV) 
// running from every city: the for loop calls "countReachable" V times O(V)

// SC: O(V + E) or O(V^2)
// adj list: O(V + E)
// dist arr: O(V)
// min heap: O(E)