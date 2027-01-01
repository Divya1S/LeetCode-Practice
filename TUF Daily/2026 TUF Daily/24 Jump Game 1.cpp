//Greedy Algorithm
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int maxIndex = 0; //farthest idx reachable so far

        for (int i = 0; i < n; i++) {
            //if the curr idx is beyond our farthest reach we are stuck
            if(i > maxIndex) {
                return false;
            }

            //greedily update the farthest index we can reach from position i
            maxIndex = max(maxIndex, i + nums[i]);

            //early exit: stop as soon as the last index is reachable
            if (maxIndex >= n-1) {
                return true;
            }
        }

        return true;
    }
};

// TC: O(n)
// where n is the length of nums 
// The loop visits each element at most once 

// SC: O(1)