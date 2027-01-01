// Prefix-Suffix Greedy Matching(using Two Pointers)
// class Solution {
// public:
//     bool canMakeSubsequence(string s, string t) {
//         int n = s.length(); //i 
//         int m = t.length(); //j

//         //leftFirstFreeIdx[i] stores the first available index in t
//         vector<int> leftFirstFreeIdx(n, 100001);
//         int j = 0;
//         for (int i = 0; i < n; i++) {
//             // Advance pointer j in t until it matches s[i]
//             while(j < m && t[j] != s[i]) {
//                 j++;
//             }
//             if (j == m) {
//                 break;
//             }

//             leftFirstFreeIdx[i] = j+1; // Next free index in t starts at j + 1
//             j++; 
//         }
        
//         // rightFirstFreeIdx[i] stores the last available index in t
//         vector<int> rightFirstFreeIdx(n, -1);
//         j = m-1;
//         for (int i = n-1; i >= 0; i--) {
//             // Move pointer j backward in t until it matches s[i]
//             while(j >= 0 && t[j] != s[i]) {
//                 j--;
//             }
//             if (j < 0) {
//                 break;
//             }

//             rightFirstFreeIdx[i] = j-1; // Previous free index in t ends at j - 1
//             j--;
//         }

//         for (int i = 0; i < n; i++) {
//             int leftFree = (i - 1 >= 0) ? leftFirstFreeIdx[i-1] : 0;
//             int rightFree = (i + 1 < n) ? rightFirstFreeIdx[i+1] : m-1;

//             // If at least one index in t remains between the prefix and suffix matches,
//             // we can match s[i] to that character in t.
//             if(leftFree <= rightFree) {
//                 return true;
//             }
//         }

//         return false;
//     }
// };

// n = length of s 
// m = length of t

// TC: O(n + m) 
// left to right pass:
// i runs upto n times and j only increments up to m times total across all iterations taking O(n + m) time 
// right to left pass:
// i runs up to n times and j only decrements from m - 1 down to -1 total taking O(n + m)
// final check: iterates n times in O(n)

// SC: O(n)
// 2 aux arrays 

// Method Name: Space-Optimized Dynamic Programming (also called Greedy State Tracking).
class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int targetLen = s.size();

        // Longest prefix of `s` matched so far using 0 replacements
        int matchedZeroRep = 0;

        // Longest prefix of `s` matched so far using at most 1 replacement
        int matchedOneRep = 0;

        for (char currentChar : t) {
            // 1. Advance the 1-replacement state with an exact match
            if (matchedOneRep < targetLen && s[matchedOneRep] == currentChar) {
                matchedOneRep++;
            }

            // 2. Or spend our 1 replacement right now to turn s[matchedZeroRep] into currentChar
            //    (Must happen BEFORE updating matchedZeroRep so currentChar isn't used twice)
            if (matchedZeroRep < targetLen) {
                matchedOneRep = max(matchedOneRep, matchedZeroRep + 1);
            }

            // 3. Advance the 0-replacement state with an exact match
            if (matchedZeroRep < targetLen && s[matchedZeroRep] == currentChar) {
                matchedZeroRep++;
            }

            // Early exit as soon as all of `s` is matched with at most 1 replacement
            if (matchedOneRep == targetLen) {
                return true;
            }
        }

        return false;
    }
};

m = t.size()

// TC: O(m)
// the loop visits each character of t at most once and does O(1) work per step 
// SC: O(1)