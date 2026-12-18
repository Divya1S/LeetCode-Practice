//DSU
// Start with n seperate components (each node is its own parent). For every edge [u,v] check whether u and v belong to different sets if they do merge them with unionSets and decrement the component count by 1

class Solution {
private: 
    vector<int> parent;
    vector<int> rank;

    //Find with Path compression 
    //Finds the root representative of node i and flattens the tree
    //by pointing every visited node directly to the root 
    int find(int i) {
        if(i == parent[i]) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    //Union by Rank 
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        //Already in the same connected component
        if (x_parent == y_parent) {
            return;
        }

        if(rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        }
        else if(rank[y_parent] > rank[x_parent]) {
            parent[x_parent] = y_parent;
        }
        else {
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        //initialize DSU structures for n nodes 
        parent.resize(n);
        rank.assign(n, 0);

        //Initially every node is its own parent (n isolated components)
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        int components = n;

        //Process each undirected edge 
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            //Only decrement components when merging two distinct sets 
            if (find(u) != find(v)) {
                unionSets(u, v);
                components--;
            }
        }

        return components;
    }
};

// V = n (number of vertices)
// E = edges.length (num of edges)

// TC: O(V + E * alpha(V))
// parent and rank initialization takes O(V)
// each edge performs find() and unionSets() operations 
// takes O(alphha(V)) amortized time 

// SC: O(V)
