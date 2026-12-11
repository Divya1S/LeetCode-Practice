//DSU + Hash Map
class Solution {
public:
    vector<int> parent;
    vector<int> rank;
    //Path Compression
    int find(int i) {

        if (i == parent[i]) {
            return i;
        }

        return parent[i] = find(parent[i]); //path compression (flattens tree for faster future lookups)
    }

    //Union by Rank (Merges 2 sets by attaching shorter tree under taller tree)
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
            rank[y_parent] += 1; //only increase rank when both trees have equal height
        }
    }
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        int n = accounts.size();
        parent.resize(n);
        rank.assign(n, 0);

        //initialize each account as its own disjoint set 
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        //map each unique email to the first account index it appears in
        //key: email address 
        //value: account index where we first encountered that email
        //eg: mapMailNode["a@gmail.com"] = 0
        //eg: mapMailNode["b@gmail.com"] = 0
        //this tells us that we first encountered these emails in account 0
        unordered_map<string, int> mapMailNode;

        //traverse all accounts and their emails 
        //i = 0 -> John's first account 
        //i = 1 -> John's second account 
        //i = 2 -> Mary's account 
        //i = 3 -> John's third account
        for (int i = 0; i < n; i++) {
            //this visits every email inside the current account 
            //why start j from 1? bcoz the 0 index has person's name
            for (int j = 1; j < accounts[i].size(); j++) {
                //we get the current email
                string mail = accounts[i][j];

                //check whether we have encountered this email before
                if(mapMailNode.find(mail) == mapMailNode.end()) {
                    mapMailNode[mail] = i; //first time seeing this email, (we store the email and current account index)
                }
                //the email already exists
                //Note: We do not store every email under its final root at this stage.
                //We only remember the first account index where each email appeared
                else {
                    unionSets(i, mapMailNode[mail]); //duplicate email: merge 2 accounts
                }

            }
        }

        //Group all unique emails under their ultimate root account(ultimate parent)
        vector<vector<string>> mergedMail(n); //collect all emails belonging to same group

        //traverse the email map
        for(const auto& it : mapMailNode) {
            string mail = it.first; //key: email
            
            //find the ultimate parent 
            //it.second is the account index where the email was first encountered 
            //but that account might have been merged into another account 
            //so we call find(it.second) this gives us the ultimate parent of that account
            int node = find(it.second); //value: account index
            mergedMail[node].push_back(mail); //we put the email into the vector corresponding to its ultimate parent
        }

        //After processing all emails, our grouping might look like this:
        // mergedMail[0] = {
        //     "a@gmail.com",
        //     "b@gmail.com",
        //     "c@gmail.com",
        //     "e@gmail.com"
        // };

        // mergedMail[1] = {};

        // mergedMail[2] = {
        //     "d@gmail.com"
        // };

        // mergedMail[3] = {};

        //Format final result: prepend owner's name and sort emails lexicographically
        //In the above step we have grouped the emails, but we still need to:
        //1. Add the person's name 
        //2. Sort the emails 
        //3. Put everything into the answer
        vector<vector<string>> ans;

        //traverse all possible above shown roots(mergedMail)
        for(int i = 0; i < n; i++) {
            if(mergedMail[i].size() == 0) continue; //skip empty groups

            //as the problem requires emails to be in lexicographical (dictionary-like)
            sort(mergedMail[i].begin(), mergedMail[i].end());

            //temp vector will represent one merged account 
            //temp = {
            //     "John",
            //     "a@gmail.com",
            //     "b@gmail.com"
            // };
            vector<string> temp;
            //add the person's name, accounts[i][0] contains person's name
            temp.push_back(accounts[i][0]);

            //add all the sorted emails
            //temp = {
            //     "John",
            //     "a@gmail.com",
            //     "b@gmail.com",
            //     "c@gmail.com",
            //     "e@gmail.com"
            // };
            //             
            for (const auto& mail : mergedMail[i]) {
                temp.push_back(mail);
            }

            //add this merged account to the answer
            ans.push_back(temp);
        }

        return ans;
    }
};

// N = number of accounts 
// K = maximum num of emails in an account (so total emails <= N * K)

// TC: O(N * Klog(N * K))
// Union-Find operations: O(N * K * alpha(N)) where alpha is inverse Ackermann function (effectively constant)

// Sorting: in worst case all emails merged into a single account 
// taking O(N * K log(N * K)) comparisons.
// This dominates the overall runtime 

// SC: O(N * K)
// DSU arrays(parent, rank): O(N)
// Hashmap & other arrs take: O(N * K) to store all unique emails 