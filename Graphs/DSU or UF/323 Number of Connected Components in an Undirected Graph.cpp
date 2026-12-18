LeetCode 323. Number of Connected Components in an Undirected Graph: (Leetcode Premium)
You have an undirected graph of n nodes labeled from 0 to n - 1. 
You are given an integer n and an array edges where edges[i] = [ai, bi] indicates that there is an undirected edge between ai and bi.

Return the total number of connected components in the graph.

Examples
Input: n = 5, edges = [[0,1], [1,2], [3,4]]
Output: 2
Explanation: Nodes {0, 1, 2} form one connected component and {3, 4} form a second.

Input: n = 5, edges = [[0,1], [1,2], [2,3], [3,4]]
Output: 1
Explanation: All five nodes {0, 1, 2, 3, 4} are connected in a single component.

Example 3 (Quick Check)
Input: n = 5, edges = [[0,1]]
Output: 4
Explanation: {0, 1} are merged into one component, while {2}, {3}, and {4} remain isolated components.

Constraints: 
1 <= n <= 2000
1 <= edges.length <= 5000
edges[i].length == 2
0 <= ai <= bi < n
ai != bi
There are no repeated edges 

(Disjoint Set Union)
Start with n separate components (each node is its own parent). 
For every edge [u, v], check whether u and v belong to different sets—if they do, 
merge them with unionSets and decrement the component count by 1.

class Solution {
private:
    vector<int> parent;
    vector<int> rank;

    // Find with Path Compression:
    // Finds the root representative of node i and flattens the tree
    // by pointing every visited node directly to the root.
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }
        return parent[i] = find(parent[i]);
    }

    // Union by Rank:
    // Attaches the shorter tree under the root of the taller tree
    // to keep the tree height minimal.
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        // Already in the same connected component
        if (x_parent == y_parent) {
            return;
        }

        if (rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        } else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        } else {
            // Equal rank: attach x's tree under y and increment y's rank
            parent[x_parent] = y_parent;
            rank[y_parent] += 1;
        }
    }

public:
    int countComponents(int n, vector<vector<int>>& edges) {
        // Initialize DSU structures for n nodes
        parent.resize(n);
        rank.assign(n, 0);

        // Initially, every node is its own parent (n isolated components)
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        int components = n;

        // Process each undirected edge
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            // Only decrement components when merging two distinct sets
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
// parent and rank arrays 

