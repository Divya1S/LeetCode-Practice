//DSU
class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    //Path Compression 
    int find(int i) {
        if(i == parent[i]) {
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
        else if(rank[y_parent] > rank[x_parent]) {
            parent[x_parent] = y_parent;
        }
        else {
            parent[x_parent] = y_parent;
            rank[y_parent]++;
        }
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();

        parent.resize(n, 0);
        for(int i = 0; i < n; i++) {
            parent[i] = i;
        }

        rank.resize(n, 0);

        for(auto &p : pairs) {
            unionSets(p[0], p[1]);
        }

        unordered_map<int, vector<int>> mp; //key:group's root/ultimate parent value:all indices belonging to that group
        for(int i = 0; i < n; i++) {
            int root = find(i);
            mp[root].push_back(i);
        }

        for (auto& [root, indices] : mp) {
            string chars;
            for(int &idx : indices) {
                chars += s[idx];
            }

            sort(begin(chars), end(chars));

            for(int k = 0; k < indices.size(); k++) {
                int idx = indices[k];
                s[idx] = chars[k];
            }
        }

        return s;
    }
};

// V = n (length of s) and E = pairs.size()

// TC: O(E * alpha(V) + VlogV)
// initalization: O(V) to set up parent and rank 
// union ops: O(E * alpha(V)) 
// grouping components: O(V * alpha(V)) for calling find on each index 
// sorting characters: in worst case all V indices belong to a single connected component taking O(VlogV) 

// SC: O(V)
// parent and rank vectors take O(V)
// mp stores every index from 0 to V - 1 exactly once across all vectors taking O(V) 
// chars takes up to O(V) in worst case (one large component)
// recursion stack of find() takes O(logV)
