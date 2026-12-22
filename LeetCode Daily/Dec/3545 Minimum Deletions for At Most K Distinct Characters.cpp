class Solution {
public:
    int minDeletion(string s, int k) {
        vector<int> freq(26, 0);

        //Count freq of each character 
        for (char &ch : s) {
            freq[ch - 'a']++;
        }

        //sort them in ascending order 
        sort(freq.begin(), freq.end());

        //Now leave lask k unique characters and remove all remaining
        return accumulate(freq.begin(), freq.end() - k, 0);
    }
};

// TC: O(n)
// counting character freq takes O(n)
// sorting fixed-size vector = O(1)
// accumulate: O(1)

// SC: O(1)