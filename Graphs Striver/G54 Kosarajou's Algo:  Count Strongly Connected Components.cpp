Problem Statement:
Count Strongly Connected Components 
Given a directed graph with V vertices labeled from 0 to V - 1 represented by the adjacency list adj[][]
find the number of strongly connected components (SCCs) in the graph.

A strongly connected component is a maximal set of vertices in which every vertex is reachable 
from every other vertex in the same set.

//Kosaraju's Algorithm 
class Solution {
private:
    //Perform DFS on the original graph and push vertices onto the stack in order of their finishing time 
    void fillOrder(int u, const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& st) {
        visited[u] = true; 

        for(int v : adj[u]) {
            if(!visited[v]) {
                fillOrder(v, adj, visited, st);
            }
        }

        //All outgoing paths from u are explored; record its finish order 
        st.push(u);
    }

    //Perform DFS on the transpose graph to mark all vertices belonging to the current scc
    void dfsTranspose(int u, const vector<vector<int>>& transpose, vector<bool>& visited) {
        visited[u] = true;

        for (int v : transpose[u]) {
            if(!visited[v]) {
                dfsTranspose(v, transpose, visited);
            }
        }
    }

public: 
    //Returns the total number of Strongly Connected Components (SCCs)
    //in the directed graph with V vertices (0 to V-1)
    int countSCC(int V, vector<vector<int>>& adj) {
        stack<int> st;
        vector<bool> visited(V, false);

        //step 1: order vertices by dfs finishing time on the original path 
        for (int i = 0; i < V; i++) {
            if(!visited[i]) {
                fillOrder(i, adj, visited, st);
            } 
        }

        //step 2: build the transpose graph by reversing all directed edges 
        vector<vector<int>> transpose(V);
        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                transpose[v].push_back(u);
            }
        }

        //Reset visited array before running DFS on the transpose graph 
        fill(visited.begin(), visited.end(), false);

        //step 3: process vertices in decreasing order of finishing time 
        int sccCount = 0;
        while(!st.empty()) {
            int u = st.top();
            st.pop();

            if(!visited[u]) {
                //every unvisited vertex starts a new SCC 
                dfsTranspose(u, transpose, visited);
                sccCount++;
            }
        }

        return sccCount;
    }
}

// TC: O(V + E)
// fill DFS(fillOrder): visits every vertex and edge once O(V + E)
// build transpose graph: iterates over all adjacency lists: O(V + E)
// second DFS(dfsTranspose): visits every vertex and reversed edge once: O(V + E)

// SC: O(V + E)
// transpose graph: O(V + E)
// aux structures: visited array, stack, DFS recursion call stack takes O(V) each 
