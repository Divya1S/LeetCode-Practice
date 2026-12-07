//Hierholzer's Algorithm to find an Eulerian Path(a path that visits every edge in a graph exactly once) in a directed graph

//Graph + Eulerian Path + Hierholzer's Algo (Iterative DFS)

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        //build adjacency list 
        unordered_map<int, vector<int>> adj;

        //build indegree and outdegree 
        unordered_map<int, int> indegree, outdegree;
        //key - node 
        //value - indegree/outdegree 

        for (auto& edge : pairs) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            outdegree[u]++;
            indegree[v]++;
        }

        //Find the startNode of the Euler Path 
        //for directed Eulerian Path the starting node must have: Outdegree - Indegree = 1
        //starting node: outdegree - indegree = 1
        //ending node: outdegree - indegree = 1
        //All intermediate nodes: indegree = outdegree
        int startNode = pairs[0][0];

        for (auto &it : adj) {
            int node = it.first;
            if(outdegree[node] - indegree[node] == 1) {
                startNode = node; //we make the node as our starting node
                break; //we stop searching because we have found our starting node
            }
        }

        //what happens if no node has diff of 1?
        //this means we have an Eulerian circuit, where the starting and ending nodes are same. In that case, we can start from any node with an outgoing edge. That's why we initially choose pairs[0][0]

        //Do Iterative DFS (Hierholzer Algo) using stack
        vector<int> EulerPath; 
        stack<int> st;
        st.push(startNode);

        while(!st.empty()) {
            int curr = st.top();
            if(!adj[curr].empty()) { //if check whether curr node has any outgoing edges remaining
                int ngbr = adj[curr].back(); //we get the last neighboring node from the adj list 
                //adj[11] = {9};
                //ngbr = 9;
                //why we use back()? bacause we can easily get the last neighbor and remove it using pop_back()
                adj[curr].pop_back(); //we remove the edge bcoz every pair must be used exactly once
                st.push(ngbr);
            }
            else { //when the curr node has no outgoing edges reamining we add it to our EulerPath
                EulerPath.push_back(curr);
                st.pop();
            }
        }

        //we add the node to EulerPath only when it has no outgoing edges remaining 
        //we don't add nodes immediately when we first vist them 
        //This is what makes Hierholzer's Algo work

        //build your result 
        reverse(EulerPath.begin(), EulerPath.end());
        vector<vector<int>> result;

        for(int i = 0; i < EulerPath.size()-1; i++) {
            result.push_back({EulerPath[i], EulerPath[i+1]});
        }
        
        return result;
    }
};

// E = num of pairs(edges)
// V = num of unique nodes (vertices)
// Since every node comes from an edge V <= 2E meaning O(V + E) simplifies to O(E)

// TC: O(V + E) or O(E) on average 
// building a graph: iterating over pairs to populate adj, indegree, and outdegree takes O(E) time 
// Finding startNode: Iterating over adj takes O(V) time 
// Iterative DFS: Each edge is popped from adj and pushed onto the stack exactly once taking O(V + E) time 
// building a result: reversing EulerPath (E + 1 elements) and constructing result takes O(E) time 

// SC: O(V + E) or O(E)
// adj stores all E edges across up to V keys: O(V + E)
// indegree and outdegree each store up to V entries: O(V)
// stack, EulerPath, result each hold upto E + 1 elements: O(E)