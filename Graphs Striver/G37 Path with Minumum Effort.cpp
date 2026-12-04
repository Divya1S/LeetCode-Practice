//Dijkstra's Algorithm
class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();

        //Min-heap storing {effort, row, col}
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;

        //track the minimum effort needed to reach each cell 
        vector<vector<int>> dist(rows, vector<int>(cols, INT_MAX));
        dist[0][0] = 0;
        pq.push({0, 0, 0});

        //4 directional movement 
        int dr[4] = {-1, 1, 0, 0};
        int dc[4] = {0, 0, -1, 1};

        while(!pq.empty()) {
            auto [effort, r, c] = pq.top();
            pq.pop();

            //early exit: first time popping the destination guarantees minimum effort 
            if (r == rows - 1 && c == cols - 1) {
                return effort;
            }

            //skip outdated entires in the priority queue 
            if (effort > dist[r][c]) {
                continue;
            }

            //exploring 4 neighbors
            for (int d = 0; d < 4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if(nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int newEffort = max(effort, abs(heights[r][c] - heights[nr][nc]));

                    if(newEffort < dist[nr][nc]) {
                        dist[nr][nc] = newEffort;
                        pq.push({newEffort, nr, nc});
                    }
                }
            }
        }

        return 0;
    }
};

// R = number of rows 
// C = number of cols 

// TC: O(R * C log(R * C))
// each of the R * C cells has at most 4 edges that is atmost O(R * C) pushes to priority queue and each heap operation takes O(log(R * C)) time 

// SC: O(R * C)
// to store the dist matrix and elements in priority queue