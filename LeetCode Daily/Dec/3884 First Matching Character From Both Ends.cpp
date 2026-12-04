class Solution {
public:
    int firstMatchingIndex(string s) {
        int n = s.length();

        for (int i = 0; i <= n/2; i++) {
            if(s[i] == s[n - i - 1]) {
                return i;
            }
        }
        return -1;
    }
};

// TC: O(N)
// N is the len of s (atmost (n/2) + 1 iterations)
// SC: O(1)