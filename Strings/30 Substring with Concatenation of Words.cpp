//Sliding Window + Hash Map (Freq Counter)
//Bcoz every string in words has the exact same length (wordLen) you don't need to check permutations or slide one chracter at a time 
// Instead you treat s as a stream of wordLen sized chunks:
// 1. Offset Passes:
// A valid concat substring can start at any index modulo wordLen 
// Running wordLen independent sliding window starting at offsets 
// 0, 1, ...wordLen - 1 covers every possible alignment in s 

// 2. Expand and Shrink: 
// Move right forward by wordLen each step. Track word frequencies in the current window with a hash map(windowCount)
// -if word's count exceeds its required count in targetCount, shrink window from left (in steps of wordLen) until the excess is removed 
// -if the word is not in targetCount, at all, no valid substring can cross it, clear the window and jump left past it 
// -Whenever the number of matches words equals words.size(), left is valid starting index 

class Solution {
public:
    vector<int> findSubstring(string s, vector<string>& words) {
        vector<int> result;
        if (s.empty() || words.empty()) return result;

        int n = s.length();
        int wordCount = words.size();
        int wordLen = words[0].length(); //getting the len of word from by calculating the len of word at index 0

        int totalLen = wordCount * wordLen;

        if (n < totalLen) return result;

        //Freq map of all required words 
        unordered_map<string, int> targetCount;
        for (const string& w : words) {
            targetCount[w]++;
        }

        //Run a word-aligned sliding window for each possible starting offset 
        for (int offset = 0; offset < wordLen; offset++) {
            unordered_map<string, int> windowCount;
            int left = offset;
            int matchedWords = 0;

            for(int right = offset; right + wordLen <= n; right += wordLen) {
                string word = s.substr(right, wordLen);

                if(targetCount.find(word) != targetCount.end()) {
                    windowCount[word]++;
                    matchedWords++;


                    //Shrink from the left while we have too many copies of "word"
                    while(windowCount[word] > targetCount[word]) {
                        string leftWord = s.substr(left, wordLen);
                        windowCount[leftWord]--;
                        matchedWords--;
                        left += wordLen;
                    }

                    //All words matched with exact frequencies 
                    if (matchedWords == wordCount) {
                        result.push_back(left);
                    }
                }
                else {
                    //invalid word breaks any valid window; reset completely
                    windowCount.clear();
                    matchedWords = 0;
                    left = right + wordLen;
                }
            } 
        }

        return result;
    }
};

// N = s.length() M = words.size() and L = words[0].length()

// TC: O((N + M) * L)
// targetCount = O(M * L)
// Sliding Window: O(N * L) 

// SC: O(M * L) 
// targetCount: O(M * L)
// windowCount: O(M * L)