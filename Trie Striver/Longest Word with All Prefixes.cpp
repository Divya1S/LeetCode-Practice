Problem Statement:
Given an array of strings words of size N, find the longest complete string in the array.
A string is called a complete string if every non-empty prefix of that string is also present in the array words.
If multiple complete strings have the same maximum length, return the lexicographically smallest one.
If no complete string exists, return "None" (note: LeetCode 1858 expects an empty string "" instead).

Constraints:
1 <= N <= 10^5
1 <= words[i].length <= 10^5
Total sum of lengths of all strings <= 10^5
All strings consist of lowercase English letters('a' to 'z')

Examples
Example 1
Input: words = ["n", "ni", "nin", "ninj", "ninja", "ninga"]
Output: "ninja"
Explanation:"ninja" has prefixes "n", "ni", "nin", "ninj", "ninja" — all of them exist in words."ninga" is invalid because its prefix "ning" is missing from words.
Among all valid complete strings ("n", "ni", "nin", "ninj", "ninja"), "ninja" is the longest.

Example 2 (Tie-Breaking)
Input: words = ["a", "b", "ba", "bc", "ab", "ac"]
Output: "ab"
Explanation: "ab", "ac", "ba", and "bc" are all complete strings of length 2. 
Lexicographically, "ab" is the smallest.

Example 3 (No Valid Answer)
Input: words = ["ab", "bc"]
Output: "None"
Explanation: Neither "a" nor "b" is present in the array, 
so no string has all of its prefixes present.

Method & Technique Used: Prefix Validation via Trie
Using a hash set would require generating and hashing every substring prefix for every word, incurring repeated string slicing overhead. A standard boolean-flag Trie solves this cleanly in two passes:

Build the Trie: Insert every word from words into the Trie, setting isEnd = true at the final character of each word.

Validate Prefixes: For each word, walk down the Trie character by character from the root. A word is a complete string if and only if every single node visited along its path has isEnd == true.

Track the Best Answer: Whenever a word passes validation, update longest if the current word is strictly longer, or has equal length and is lexicographically smaller (word < longest).

struct Node {
    Node* links[26] = {nullptr}; //child pointers for 'a' to 'z'
    bool isEnd = false; //marks the end of an inserted word 

    bool containsKey(char ch) {
        return links[ch - 'a'] != nullptr;
    }

    Node* get(char ch) {
        return links[ch - 'a'];
    }

    void put(char ch, Node* node) {
        links[ch - 'a'] = node;
    }

    void setEnd() {
        isEnd = true;
    }

    bool isWordEnd() {
        return isEnd; 
    }
};

class Trie {
private: 
    Node* root;
public: 
    Trie() {
        root = new Node();
    }

    //Insert a word into the Trie 
    void insert(const string& word) {
        Node* node = root;
        for (char ch : word) {
            if (!node->containsKey(ch)) {
                node->put(ch, new Node());
            }
            node = node->get(ch);
        }
        node->setEnd();
    }

    //Check if every prefix of 'word' is marked as a complete word in the Trie 
    bool checkIfAllPrefixesExist(const string& word) {
        Node* node = root;
        for (char ch : word) {
            if(!node->containsKey(ch)) {
                return false;
            }
            node = node->get(ch);
            //If any intermediate prefix is not a valid word, stop immediately 
            if (!node->isWordEnd()) {
                return false;
            }
        }
        return true;
    }
};

string completeString(int n, vector<string>& words) {
    Trie trie;

    //step 1 insert all words into the Trie 
    for (const string& word : words) {
        trie.insert(word);
    }

    string longest = "";

    //step2 check each word to see if all of its prefixes exist 
    for (const string& word : words) {
        if(trie.checkIfAllPrefixesExist(word)) {
            //Update if longer or same length and lexicographically smaller 
            if(word.length() > longest.length()) {
                longest = word;
            }else if (word.length() == longest.length() && word < longest) {
                longest = word;
            }
        }
    }

    //return None if no complete string was found 
    return longest.empty() ? "None" : longest;
}

int main() {
    vector<string> words = {"n", "ni", "nin", "ninj", "ninja", "ninga"}
    count << completeString(words.size(), words) << endl;
    return 0;
}

N be the number of words
L be the average length of each word
S = be the total number of characters across all words

Building the Trie: O(S) or O(N * L)
Every character of every word is inserted once in $O(1)$ time.

Checking All Prefixes: O(S) or O(N * L)
Each word is traversed once down the Trie; 
lexicographical tie checks take at most O(L) per valid candidate.

Total Time Complexity: O(S) or O(N * L)
Linear in the total number of characters in the input.

Space Complexity: O(S * 26) = O(S) or O(N * L)
in the worst case, where no strings share prefixes and every character allocates a Node with 26 child pointers.