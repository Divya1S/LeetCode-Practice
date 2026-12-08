//Brute Force 
class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        int n = g.size();
        int m = s.size();
        vector<bool> used(m, false);
        int count = 0;

        for (int iptr = 0; iptr < n; iptr++) {
            int bestIdx = -1;
            for (int jptr = 0; jptr < m; jptr++) {
                if (!used[jptr] && s[jptr] >= g[iptr]) {
                    if (bestIdx == -1 || s[jptr] < s[bestIdx]) {
                        bestIdx = jptr;
                    }
                }
            }
            if (bestIdx != -1) {
                used[bestIdx] = true;
                count++;
            }
        }

        return count;
    }
};

// TC: O(n * m) TLE on large inputs 
// SC: O(m) for 'used' array


//Optimal Approach 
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