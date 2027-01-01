//char-by-char sequential matching
// class Solution {
// public:
//     bool isPrefixString(string s, vector<string>& words) {
//         int n = s.length();

//         int i = 0;

//         for (string& word : words) {
//             for (char ch : word) {
//                 if (i < n && ch == s[i]) {
//                     i++;
//                 }else {
//                     return false;
//                 }
//             }

//             if(i == n) {
//                 return true;
//             }
//         }

//         return false;
//     }
// };

//N = len of s 
//M = total number of characters across all strings in words
// TC: O(N) more tightly O(min(N,M)) 

// SC: O(1)

class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        string check; 

        for (string &word : words) {
            check += word;

            if(check == s) {
                return true;
            }

            if(check.length() >= s.length()) {
                return false;
            }
        }

        return false;
    }
};

// N = s.length()
// K = len of last word appended before the loop stops 

// TC: O(N + K)
// a common trap is thinking this(comparing (check == s)) makes the loop O(N^2)
// but it does not as the string operator checks the lengths first in O(1) time 

// SC: O(N + K)
// this builds a new string check in memory 
// just before terminating check can hold up to N - 1 + K characters
