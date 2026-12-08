//Two pointer approach with 2 sorted arrays 
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {

        sort(g.begin(), g.end());
        sort(s.begin(), s.end());

        int iptr = 0;
        int jptr = 0;

        int n = g.size();
        int m = s.size();

        while(iptr < n && jptr < m) {
            if(s[jptr] >= g[iptr]) {
                iptr++;
            }
            jptr++;
        }

        return iptr;
    }
};

// TC: O(nlogn + mlogm)
// both dominated by the sorting arrays 
// Also O(n + m) single pass 

// SC: O(1)