class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        int n = nums.size();

        int totalSum = 0;
        for (int &x: nums) {
            totalSum += x;
        }

        int cs = 0;

        for(int i = 0; i < n; i++) {
            int ls = cs;
            int rs = totalSum - ls - nums[i];

            if(ls == rs) {
                return i;
            }

            cs += nums[i];
        }

        return -1;
    }
};

// TC: O(n)
// O(n) + O(n)

// SC: O(1)