//1D Dynamic Programming combined with last-occurrence tracking
class Solution {
public:
    long long appealSum(string s) {
        vector<int> last(26, -1);
        long long ans = 0;
        int sum = 0;
        for (int i = 0; i < s.size(); i++) {
            int c = s[i] - 'a';
            sum += i - last[c];
            ans += sum;
            last[c] = i;
        }

        return ans;
    }
};

// n = len of s 

// TC: O(n)
// 26 size arr = O(1)
// single loop performs n iterations 

// SC: O(1)