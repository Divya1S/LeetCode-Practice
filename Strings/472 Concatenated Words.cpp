//Recursion with memoization 
class Solution {
public:
    bool isConcatenated(string word, unordered_set<string>& st, unordered_map<string, bool>& memo) {

        if(memo.find(word) != memo.end()) {
            return memo[word];
        }

        int l = word.length();

        for (int i = 0; i < l; i++) {
            string prefix = word.substr(0, i+1);
            string suffix = word.substr(i+1);

            if((st.find(prefix) != st.end() && isConcatenated(suffix, st, memo))
            || (st.find(prefix) != st.end() && st.find(suffix) != st.end())) {
                return memo[word] = true;
            }
        }

        return memo[word] = false;
    }
    vector<string> findAllConcatenatedWordsInADict(vector<string>& words) {
        int n = words.size();

        unordered_set<string> st(words.begin(), words.end());
        vector<string> result;
        unordered_map<string, bool> memo;

        for(int i = 0; i < n; i++) {
            string word = words[i];

            if(isConcatenated(word, st, memo)) {
                result.push_back(word);
            }
        }

        return result;
    }
};

// N = Number of words in array 
// L = maximum len of word 

// TC: O(N * L^3) avg case 
// building the hash set: O(N * L)
// unique subproblems in memo: O(N * L) unique keys computed and stored in memo
// for loop runs l time: in each iteration both word.substr copies l characters 
// st.find() hashes up to l characters and passing suffix by value to isConcatenated copies up to l characters: O(l) per iteration Total work: O(l^2) ~ O(L^2)

// SC: O(N * L^2)
// set: O(N * L)
// memo: O(N * L^2)
// recursion call stack: O(L^2)
// result array: O(N * L)
