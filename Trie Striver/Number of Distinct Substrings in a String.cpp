Number of Distinct Substrings in a String 
Problem Statement:
Given a string s of length N, return the total number of distinct substrings of s, 
including the empty substring ""

A substring is a contiguous sequence of characters within the string.

Constraints:
1 <= N <= 10^3
s consists only of lowercase English letters ('a' to 'z')

Examples
Example 1
Input: s = "abab"
Output: 8
Explanation: 
The distinct substrings are "", "a", "b", "ab", "ba", "aba", "bab", and "abab" (7 non-empty + 1 empty = 8).

Example 2 (Repeated Characters)
Input: s = "aaa"
Output: 4
Explanation: The distinct substrings are "", "a", "aa", and "aaa" (3 non-empty + 1 empty = 4).

Example 3 (All Characters Distinct)
Input: s = "abc"
Output: 7
Explanation: The distinct substrings are "", "a", "b", "c", "ab", "bc", and "abc"

Method & Technique Used: Suffix Insertion in a Minimal Trie:
Generating every substring and inserting it into a unordered_set<string> requires copying and hashing each substring, 
costing O(N^3) total time and space in the worst case.

A Trie eliminates duplicate prefixes and repeated substring slicing using one key observation: 
every substring of s is a prefix of some suffix of s.

1. Iterate through every starting index i from 0 to n - 1 and treat s[i...n-1] as the current suffix.
2. Walk from the root of the Trie through each character s[j] (j from i to n - 1).
3. Because we do not need to distinguish word endings from prefixes, Node drops the isEnd flag entirely—we only store links[26].
4. Whenever a transition node->containsKey(s[j]) does not exist, create a new child node and increment count. 
Each newly created node corresponds 1-to-1 with a distinct non-empty substring.
5. Return count + 1 to account for the empty substring "".

struct Node {
    //child pointers for the 26 lowercase English letters ('a' to 'z')
    //no isEnd flag is needed bcoz every node represents a valid substring
    Node* links[26] = {nullptr};
    
    //check if a child node exits for the given character 
    bool containsKey(char ch) {
        return links[ch - 'a'] != nullptr;
    }

    //retrieve the child node for the given character 
    Node* get(char ch) {
        return links[ch - 'a'];
    }

    //Link a new child for the given character 
    void put(char ch, Node* node) {
        links[ch - 'a'] = node;
    }
};

int countDistinctSubstrings(const string& s) {
    Node* root = new Node();
    int count = 0; //counts distinct non-empty substrings
    int n = s.length();

    //start a substring from every index (covering every suffix s[i..n-1])
    for(int i = 0; i < n; i++) {
        Node* node = root;

        //extend the substring character by character to the end of the string 
        for (int j = i; j < n; j++) {
            char ch = s[j];

            //creating a new node means we discovered a new distinct substring 
            if (!node->containsKey(ch)) {
                node->put(ch, new Node());
                count++;
            }
            node = node->get(ch);
        }
    }
    //Add 1 to include the empty substring ""
    return count + 1;
}

int main() {
    cout << countDistinctSubstrings("abab") << endl; // Output: 8
    cout << countDistinctSubstrings("aaa") << endl;  // Output: 4
    cout << countDistinctSubstrings("abc") << endl;  // Output: 7
    return 0;
}

N = length of the input string s 
TC: O(N^2)
the outer and inner loop run N(N+1)/2 times total doing O(1) pointer lookups and allocations per step 

SC: O(N^2)
In worst case (when almost all substrings are distinct) up to O(N^2) nodes are allocated 
each holding 26 pointers O(N^2 * 26) = O(N^2)

