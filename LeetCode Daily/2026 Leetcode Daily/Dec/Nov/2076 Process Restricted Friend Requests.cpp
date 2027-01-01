//DSU
class Solution {
private:
    vector<int> parent;
    vector<int> rank;

    //Path Compression 
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]);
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
        else {
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<bool> result;

        for(auto& req : requests) {
            int u = req[0];
            int v = req[1];

            int rootU = find(u);
            int rootV = find(v);

            bool canBeFriends = true;

            if (rootU != rootV) {
                for (auto& restriction : restrictions) {
                    int rootX = find(restriction[0]);
                    int rootY = find(restriction[1]);

                    if ((rootX == rootU && rootY == rootV) || (rootX == rootV && rootY == rootU)) {
                        canBeFriends = false;
                        break;
                    }
                }
            }

            if(canBeFriends) {
                unionSets(u, v);
            }

            result.push_back(canBeFriends);
        }

        return result;
    }
};

// n: no of nodes 
// R: no of restrictions 
// Q: no of requests 

// TC: O(n + Q * R * alpha(n))
// DSU initialization: resizing parent and rank and initializing parent[i] = i takes O(n)
// Processing Requests: The outer loop runs Q times in each iteration:
// calling find(u) and find(v) takes O(alpha(n)) amortized time 
// when rootU != rootV inner loop iterates through all R restrictions calling find() twice per restiction this takes O(R * alpha(n))
// calling union takes O(alpha(n))

// SC: O(n)
// parent and rank vectors: O(n)
// recursion stack for find() takes logn
// result vector O(Q)