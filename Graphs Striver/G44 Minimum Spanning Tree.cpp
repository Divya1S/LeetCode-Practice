Minimum Spanning Tree(MST):
MST is one of the most imp concepts of Graph. 
It is commonly used in problems involving connecting cities, network computers and other 
locations at the minimum possible total cost.

There are 2 main algorithms you should know for finding an MST:
1. Krushal's Algo: 
uses Sorting + Disjoint Set Union (DSU)

2. Prim's Algorithm 
uses Greedy approach generally with Min-Heap (pq)

1. What is a Spanning Tree?
First, understand what a tree means in Graph Theory.

A Tree is an undirected graph that is:
- Connected: There is a path between every pair of vertices.
- Acyclic: It does not contain any cycle.

A Spanning Tree is a subgraph of a connected, undirected graph that:
1. Contains all the vertices of the original graph.
2. Is connected.
3. Contains no cycles.

Imagine you have 5 cities. You want to connect all 5 cities using roads. 
You can choose which roads to build, but every city must be reachable from every other 
city, and you don't need unnecessary circular connections.

2. Important Properties of a Spanning Tree
These are extremely important for understanding MST problems.

Property 1: A spanning tree always has exactly V - 1 edges
If a graph has V vertices, any spanning tree of that graph contains exactly:
V - 1 edges 

Why?
A tree with one vertex has zero edges.
Whenever we add another vertex to a tree, we need exactly one additional edge to connect it without creating a cycle.
Therefore, for V vertices, we need V - 1 edges.

Property 2: A spanning tree is connected
Every vertex must be reachable from every other vertex.
A disconnected graph cannot have a spanning tree covering all its vertices.

Property 3: A spanning tree has no cycles
A cycle means there is an unnecessary circular connection.
Removing any one edge from that cycle still leaves the four vertices connected.
That is why a spanning tree never contains a cycle.

Property 4: There can be multiple spanning trees
One graph can have many different spanning trees.
For example, consider a graph with three vertices:
- A — B
- B — C
- A — C
You can form a spanning tree by choosing any two of these three edges.
So, the graph has three possible spanning trees.

Property 5: Removing any edge from a tree disconnects it
A tree does not contain redundant edges.
If you remove any edge from a tree, it breaks into exactly two connected components.
This property becomes useful when proving MST algorithms.

3. What Is a Minimum Spanning Tree?
Now let's introduce weights.

A Weighted Undirected Graph is a graph in which every edge has a weight or cost.

For example, imagine connecting four cities. Each road has a construction cost.

A Minimum Spanning Tree is a spanning tree whose total edge weight is minimum among 
all possible spanning trees of the graph.

Important things to remember
An MST:
- Connects all vertices.
- Has exactly V - 1 edges.
- Contains no cycles.
- Has the minimum possible sum of edge weights.
The objective is to minimize the total cost, not necessarily the individual edge costs 
or distances between every pair of vertices.



