// DSU + Hash Map
class Solution {
public:
    vector<int> parent;
    vector<int> rank;

    // Path Compression
    int find(int i) {
        if (i == parent[i]) {
            return i;
        }
        return parent[i] = find(parent[i]); // flattens tree for faster future lookups
    }

    // Union by Rank (merges 2 sets by attaching shorter tree under taller tree)
    void unionSets(int x, int y) {
        int x_parent = find(x);
        int y_parent = find(y);

        if (x_parent == y_parent) {
            return;
        }

        if (rank[x_parent] > rank[y_parent]) {
            parent[y_parent] = x_parent;
        } else if (rank[x_parent] < rank[y_parent]) {
            parent[x_parent] = y_parent;
        } else { // rank[x_parent] == rank[y_parent]
            parent[x_parent] = y_parent;
            rank[y_parent] += 1; // only increase rank when both trees have equal height
        }
    }

    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        parent.resize(n);
        rank.assign(n, 0);

        // Initialize each account as its own disjoint set
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        unordered_map<string, int> mapMailNode;

        for (int i = 0; i < n; i++) {
            for (int j = 1; j < accounts[i].size(); j++) {
                string mail = accounts[i][j];

                // Check if we have encountered this email before
                if (mapMailNode.find(mail) == mapMailNode.end()) {
                    mapMailNode[mail] = i;
                } else {
                    unionSets(i, mapMailNode[mail]);
                }
            }
        }

        vector<vector<string>> mergedMail(n);

        for (const auto& it : mapMailNode) {
            string mail = it.first;
            int node = find(it.second);
            mergedMail[node].push_back(mail);
        }

        vector<vector<string>> ans;

        for (int i = 0; i < n; i++) {
            if (mergedMail[i].empty()) continue;

            sort(mergedMail[i].begin(), mergedMail[i].end());

            vector<string> temp;
            temp.push_back(accounts[i][0]);

            for (const auto& mail : mergedMail[i]) {
                temp.push_back(mail);
            }

            ans.push_back(temp);
        }

        return ans;
    }
};
