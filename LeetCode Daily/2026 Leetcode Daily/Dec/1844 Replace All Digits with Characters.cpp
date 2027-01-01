class Solution {
public:
    string replaceDigits(string s) {
        int n = s.length();
        for(int i = 1; i < n; i+=2) {
            s[i] = s[i-1] +  (s[i] - '0');
            //s[i] - '0': convert the digit character into an integer (get ASCII value in int form and replace there to get the difference)
            //s[i-1]: access the character immediately before the digit 
            //s[i-1] + digit: shift the previous character forward 
        }

        return s;
    }
};

// TC: O(n) 
// single pass over the odd indices 

// SC: O(1)