//Using Kosaraju's Algorithm

//Coz every employee has exactly one outgoing edge (u -> favorite[u]) every Strongly Connected Component(SCC) of size 2 or more is guaranteed to be a simple directed cycle 
// Using Kosaraju's Algo to extract all SCCs splits the problem into 2 cases: 

// 1. Cycles of length >= 3: 
// Only one such cycle can sit at the table at a time (no external branches can attach without breaking someone's adjacency to their favourite). We track the maximum SCC size >= 3

// 2. Cycles of length 2(mutual favorites a <-> b):
// Both a and b can bring the longest incoming chain of employees pointing into them.
// Unlike larger cycles, multiple 2-cycle groups can sit together around the same table, so we sum their sizes.

class Solution {
private:
    //(Kosaraju) DFS on original graph to push vertices onto the stack in order of their finishing time 
    void fillOrder(int u, const vector<int>& favorite, vector<bool>& visited, stack<int>& st) {
        visited[u] = true;
        int v = favorite[u];

        if(!visited[v]) {
            fillOrder(v, favorite, visited, st);
        }

        //Pust vertex after its outgoing path is completely explored 
        st.push(u);
    }

    //(Kosaraju) DFS on transpose graph to collect all vertices belonging to a single SCC
    void dfsTranspose(int u, const vector<vector<int>>& transpose, vector<bool>& visited, vector<int>& scc) {
        visited[u] = true;
        scc.push_back(u);

        for (int v : transpose[u]) {
                if(!visited[v]) {
                    dfsTranspose(v, transpose, visited, scc);
            }
        }
    }

    //BFS on the transpose graph to find the longest incoming chain eding at 'start' without stepping through 'forbidden'(its mutual-favorite partner)
    int maxChainLength(int start, int forbidden, const vector<vector<int>>& transpose) {
        int maxDist = 0;
        queue<pair<int, int>> q;
        q.push({start, 1}); //{current node, chain length including start}

        while(!q.empty()) {
            auto [u, dist] = q.front();
            q.pop();
            maxDist = max(maxDist, dist);

            for (int v : transpose[u]) {
                //skipping 'forbidden' cuts the 2-cycle leaving a pure tree 
                if (v != forbidden) {
                    q.push({v, dist + 1});
                }
            }
        }

        return maxDist;
    }

public:
    int maximumInvitations(vector<int>& favorite) {
        int n = favorite.size();
        stack<int> st;
        vector<bool> visited(n, false);

        //step1: order all vertices by DFS finishing time on the original graph 
        for (int i = 0; i < n; i++) {
            if(!visited[i]) {
                fillOrder(i, favorite, visited, st);
            } 
        }

        //step 2: build the transpose graph by reversing every edge (favorite[u] => u)
        vector<vector<int>> transpose(n);
        for(int u = 0; u < n; u++) {
            transpose[favorite[u]].push_back(u);
        }

        //Reset visited array before running the second DFS pass 
        fill(visited.begin(), visited.end(), false);

        int maxCycleLen = 0; //case1: largest single cycle of length >= 3
        int twoCycleTotal = 0; //case2: sum of all 2-cycles + their longest chains

        //step 3: process vertices in decreasing finishing order to find all SCCs
        while(!st.empty()) {
            int u = st.top();
            st.pop();

            if(!visited[u]) {
                vector<int> scc;
                dfsTranspose(u, transpose, visited, scc);

                if(scc.size() >= 3) {
                    maxCycleLen = max(maxCycleLen, (int)scc.size());
                }else if (scc.size() == 2) {
                    int a = scc[0];
                    int b = scc[1];
                    twoCycleTotal += maxChainLength(a, b, transpose) + maxChainLength(b, a, transpose);
                }
                //SCCs of size 1 are non-cycle tree nodes; handled via maxChainLength
            }
        }

        return max(maxCycleLen, twoCycleTotal);
    }
};

// TC: O(n)
// iterative finishing order: O(n)
// flat transpose build: O(n)
// iterative SCC + BFS: O(n)

// SC: O(n)