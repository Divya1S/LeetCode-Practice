//Two pointer pattern (variation called Segment Partitioning) combined with adjacent block merging
class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();

        int prevSubarrayLen = 0;
        int i = 0;

        int result = 1;

        while(i < n) {
            int j = i;
            while(j + 1 < n && nums[j] <= nums[j+1]) {
                j++;
            }
            int currSubarrayLen = j - i + 1;

            //case1 Increase by +1 (increase by atmost once)
            result = max(result, min(currSubarrayLen + 1, n));

            //case2 explore merging 
            if(i >= 2) {
                bool changeLeft = (nums[i-2] <= nums[i]);
                bool changeCurr = (i+1 < n) && (nums[i-1] <= nums[i+1]);

                if(changeLeft || changeCurr) {
                    result = max(result, prevSubarrayLen + currSubarrayLen);
                }
            }

            prevSubarrayLen = currSubarrayLen;
            i = j+1;
        }

        return result;
    }
};

// TC: O(n)
// Although there is a nested while loop the outer pointer i jumps directly to j + 1 at the end of each iteration. Every element in nums is traversed once and the merge checks inside the loop run in constant O(1) time.

// SC: O(1)