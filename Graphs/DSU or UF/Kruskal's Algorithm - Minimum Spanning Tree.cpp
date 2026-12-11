//Kruskal's Algorithm (Minimum Spanning Tree) using Disjoint Set Union(DSU)
class Solution {
public: 
    vector<int> parent;
    vector<int> rank;
    //Path Compression
    int find(int i) {

        if (i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]); //path compression
    }

    //Union by Rank
    void unionSets(int x, int y) {

        int x_parent = find(x);

        int y_parent = find(y);

        if (x_parent == y_parent) {
            return;
        }

        if(rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if(rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        }
        else { //rank[x_parent] == rank[y_parent]
            parent[x_parent] = y_parent;
            rank[y_parent] += 1;
        }
    }
    int Kruskal(vector<vector<int>> &vec, int V) {
        int sum = 0;
        int edgesUsed = 0;

        for (auto &temp : vec) {
            int u = temp[0];
            int v = temp[1];
            int wt = temp[2];

            int parent_u = find(u);
            int parent_v = find(v);

            if(parent_u != parent_v) {
                unionSets(parent_u, parent_v);
                sum += wt;
                if(++edgesUsed == V - 1) {
                    break;
                }
            }
        }
        return sum;
    }
    int spanningTree(int V, vector<vector<int>> adj[]) {
        parent.resize(V);
        rank.assign(V, 0);

        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }

        vector<vector<int>> vec;

        for (int u = 0; u < V; u++) {
            for (auto &temp : adj[u]) {
                int v = temp[0];
                int wt = temp[1];

                if(u < v) {
                    vec.push_back({u, v, wt});
                }
            }
        }

        auto comparator = [](const vector<int>& vec1, const vector<int>& vec2) {
            return vec1[2] < vec2[2];
        };

        sort(vec.begin(), vec.end(), comparator);

        return Kruskal(vec, V);
    }
};

// V = number of Vertices 
// E = number of Edges 

// TC: O(V + ElogE) which simplifies to O(ElogE) and equivalently O(ElogV) for connected graphs
// DSU initialization: O(V)
// resizing and filling parent and rank arrays 
// Edge Extraction: O(V + E)
// traversing the adj list to collect unique undirected edges into vec 
// Sorting Edges: O(ElogE)
// sorting vec of size E by edge weights 
// Kruskal's Loop: O(E * alpha(V))
// iterating up to E edges 
// find() and unionSets() call takes amortized O(alpha(V)) time 

// SC: O(V + E)
// DSU arrays: parent, rank: O(V)
// vec: O(E)
// aux stack space for sort: O(logE)