class Solution {
public:
    string resultingString(string s) {
        string st; //we will create an empty string that will work like a stack
        for (char &ch : s) {
            if(!st.empty()) {
                //find the ASCII diff btwn last char and in the string and current char
                int diff = abs(st.back() - ch);
                //check whether the chars are consecutive or 'a' and 'z'
                if(diff == 1 || diff == 25) {
                    st.pop_back();
                    //skip the char and move to next one
                    continue;
                }
            }
            st.push_back(ch);
        }

        return st;
    }
};

// TC: O(n)
// SC: O(n)