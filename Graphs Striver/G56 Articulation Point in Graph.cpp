//Tarjan's Algorithm 
// Instead of removing each land cell one by one and re-running DFS, you can check whether the island can be disconnected in 1 day in a single DFS pass by finding articulation points (cut vertices) using Tarjan's algorithm.

// An articulation point is any land cell whose removal splits a connected component into two or more disconnected components.

// Core Logic:
// In one pass over the grid, track three things:
// islands: Total number of connected components.
// landCount: Total number of 1s.
// hasArticulationPoint: Whether any cell satisfies Tarjan's cut-vertex conditions.

// From those three values, the answer is immediate:
// If islands != 1 (either 0 or more than 1), return 0.
// If landCount == 1, return 1 (removing the sole land cell leaves 0 islands; Tarjan's alone won't flag a single node as an articulation point).
// If hasArticulationPoint is true, return 1.
// Otherwise, return 2.

// How Tarjan's Identifies Articulation Points:
// During DFS, each visited land cell (r, c) gets two values:
// disc[r][c]: The timestamp when the cell is first discovered.
// low[r][c]: The smallest disc value reachable from (r, c)'s DFS subtree (including via at most one back-edge to an ancestor).
// A cell (r, c) is an articulation point if either condition holds:
// Root rule: (r, c) is the root of the DFS tree (parent == -1) and has more than 1 independent child in the DFS tree.
// Non-root rule: (r, c) is not the root, and it has a DFS child (nr, nc) such that low[nr][nc] >= disc[r][c] (meaning the child's subtree has no back-edge reaching above (r, c)).

class Solution {
public:
    int m, n, timer = 0;
    bool hasArticulationPoint = false;
    const int dirs[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

    void dfs(int r, int c, int pr, int pc, vector<vector<int>>& grid, vector<vector<int>>& disc, vector<vector<int>>& low) {
        disc[r][c] = low[r][c] = timer++;
        int children = 0;

        for (auto& d : dirs) {
            int nr = r + d[0];
            int nc = c + d[1];

            if(nr < 0 || nr >= m || nc < 0 || nc >= n || grid[nr][nc] == 0) {
                continue;
            }

            if (nr == pr && nc == pc) {
                continue; //skip direct parent in DFS tree
            }

            if(disc[nr][nc] == -1) {
                //Tree edge 
                children++;
                dfs(nr, nc, r, c, grid, disc, low);
                low[r][c] = min(low[r][c], low[nr][nc]);

                //Non-articulation point check 
                if (pr != -1 && low[nr][nc] >= disc[r][c]) {
                    hasArticulationPoint = true;
                }
            }
            else {
                //Back edge to an already visited ancestor 
                low[r][c] = min(low[r][c], disc[nr][nc]);
            }
        }

        //Root articulation point check 
        if (pr == -1 && children > 1) {
            hasArticulationPoint = true;
        }
    }

    int minDays(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();

        vector<vector<int>> disc(m, vector<int>(n, -1));
        vector<vector<int>> low(m, vector<int>(n, -1));

        int islands = 0;
        int landCount = 0;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if(grid[i][j] == 1) {
                    landCount++;
                    if(disc[i][j] == -1) {
                        islands++;
                        dfs(i, j, -1, -1, grid, disc, low);
                    }
                }
            }
        }

        if(islands != 1) return 0;
        if (landCount == 1 || hasArticulationPoint) return 1;
        return 2;
    }
};

// TC: O(m * n)
// SC: O(m * n)


// Articulation Point in a Graph:
The concept of an Articulation Point is actually very simple once you understand one main idea:
An articulation point is a vertex (node) whose removal increases the number of connected components in a graph.

Let's break everything down into easy points.
1. What exactly is an Articulation Point?
Imagine a graph where all nodes are connected.

Now, remove one node and all the edges connected to it.
- If the graph gets disconnected, that node is an Articulation Point.
- If the graph remains connected, that node is NOT an Articulation Point.

Imagine two triangles connected through a common vertex.

If you remove the common vertex, the graph splits into two separate components.

Therefore, that common vertex is an articulation point.

2. Important points you must know
Point 1: Articulation Point is a vertex, not an edge.
- Articulation Point → Removing a vertex disconnects the graph.
- Bridge → Removing an edge disconnects the graph.
Point 2: We generally find articulation points in an undirected graph.

The standard algorithm uses DFS and is based on the properties of an undirected graph.

Point 3: We use DFS (Depth First Search).

DFS helps us explore the graph and understand whether a node's child subtree can reach an ancestor without going through the current node.

Point 4: We use two important arrays.
Array	Meaning
disc[]	Time when a node is first visited during DFS.
low[]	Earliest discovery time that a node or its DFS subtree can reach using tree edges and at most one back edge.

4. The MOST IMPORTANT: Conditions for Articulation Point
There are two conditions. 

Condition 1: When the node is NOT the DFS root
A node u is an articulation point if it has at least one DFS child v satisfying:
low[v] >= disc[u]}

What does this mean?
It means the child's subtree cannot reach an ancestor of u without going through u.
Therefore, removing u disconnects that child's subtree from the rest of the graph.

Condition 2: When the node IS the DFS root
This is a special case.

The root of a DFS tree is an articulation point if it has 2 or more DFS children.
DFS root children >= 2

For example:
- Root has 1 DFS child → Not an articulation point.
- Root has 2 DFS children → Articulation point.
- Root has 3 DFS children → Articulation point.
Important: Count DFS children, not the total number of adjacent vertices.

How do we update low[]?
There are two important situations during DFS.

Case 1: We find an unvisited neighbor (DFS child).

First, perform DFS on that child. After returning, update:
low[u] = min(low[u], low[v])
Here, v is the child of u.

Case 2: We find an already visited neighbor that is NOT the parent.
This is a back edge. Update:
low[u] = min(low[u], tin[v])

Notice the difference:
- DFS child → Use low[v].
- Already visited neighbor → Use disc[v].