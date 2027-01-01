class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n = nums.size();

        //Map each distinct value in nums to its current index
        unordered_map<int, int> valueToIdx; 

        //Precompute initial value -> index mappings
        for (int i = 0; i < n; i++) {
            valueToIdx[nums[i]] = i;
        }

        //Apply each replacement operation [oldValue, newValue]
        for (const auto& op : operations) {
            int oldValue = op[0];
            int newValue = op[1];

            //Retrieve the current index of oldValue in O(1) avg time
            int index = valueToIdx[oldValue];

            //Update array in place, with new value
            nums[index] = newValue;

            //Record the new value's position in map
            valueToIdx[newValue] = index;
        }

        return nums;
    }
};

// n = num of elements 
// m = num of operations

// TC: O(n + m)
// bulding the map takes O(n) and processing all operations takes O(m)
// O(1) avg time per hash map lookup and insertion 

// SC: O(n + m)
// The map starts with n entries and adds up to m new keys bcoz oldVal is never removed
// Adding valueToIdx.erase(oldValue); inside the second loop keeps the map size fixed at n elements and reduces space complexity to O(n).