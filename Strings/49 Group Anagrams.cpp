//Hash Map with Sorted Keys
class Solution {
public:
    vector<vector<string>> groupAnagrams(vector<string>& strs) {
        int n = strs.size();

        //stores final answer
        vector<vector<string>> result;

        //key: sorted string 
        //value: all original strings that have this sorted form
        unordered_map<string, vector<string>> mp;

        for(int i = 0; i < n; i++) {

            //make a copy of the current string
            //Why make copy?
            //Because we want to sort the string to create our map key, but we want to preserve the original string in the answer.
            string temp = strs[i];

            //sort the characters alphabetically
            sort(temp.begin(), temp.end());

            //use the sorted string as a key
            //Add the original string to its corresponding group
            mp[temp].push_back(strs[i]);
        }
        
        //Traverse through the map
        for(auto it : mp) {
            
            //In map 
            //it.first: key(sorted string)
            //it.second: value(vector of original strings)
            //Add the vector of anagrams to our result
            result.push_back(it.second);
        }

        return result;
    }
};

// N = num of strings in strs
// K = max length of string in strs

// TC: O(N * KlogK)
// first loop runs N times 
// sorting takes O(KlogK)

// SC: O(N * K)
// hash map: O(N * K)
// result: O(N * K)