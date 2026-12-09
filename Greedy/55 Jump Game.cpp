//Greedy Approach
class Solution {
public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        
        //tracks the farthest index reachable so far
        int maxIdx = 0;

        for (int i = 0; i < n; i++) {
            //if the current index is beyoond our max reach 
            //it's impossible to get here
            if(i > maxIdx) {
                return false;
            }

            //greedily update the farthest idx reachable from idx i
            maxIdx = max(maxIdx, i + nums[i]);

            //early exit: stop as soon as the last idx is reachable
            if(maxIdx >= n-1) {
                return true;
            }
        }

        return true;
    }
};

// TC: O(n)
// in worst case the loop iterates through all n elements of nums 

// SC: O(1)