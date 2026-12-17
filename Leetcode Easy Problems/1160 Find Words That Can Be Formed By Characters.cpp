//Using Frequency Counting
class Solution {
public:
    int countCharacters(vector<string>& words, string chars) {
        //first store the frequency of characters given in string "chars"
        //use a map or a 26 sized array (as it consists of lowercase englist letters only)
        vector<int> charCount(26, 0);

        for (char &ch : chars) {
            charCount[ch - 'a']++;
        }

        int result = 0;

        for (string& word : words) {
            //now check is this word is good 
            vector<int> wordCount(26, 0);
            for (char& ch : word) {
                wordCount[ch - 'a']++;
            }

            bool ok = true;
            for (int i = 0; i < 26; i++) {
                if (wordCount[i] > charCount[i]) {
                    ok = false; 
                    break;
                }
            }

            if (ok == true) {
                result += word.length();
            }
        }

        return result;
    }
};

// N = len of chars 
// M = num of words in words 
// K = total num of characters across all words in words 

// TC: O(N + K)

// SC: O(1)