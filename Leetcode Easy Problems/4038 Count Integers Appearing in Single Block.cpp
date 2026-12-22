class Solution {
public:
    int countSpecialIntegers(vector<int>& nums) {
        int n = nums.size();
        //key: nums[i]
        //value: how many seperate contiguous block that integer appears in 
        //eg: 
        //nums = [1, 2, 2, 1] 
        //map will look like:
        //blockCount = {
            // {1, 2},
            // {2, 1}
        //}
        //1 appears in 2 seperate blocks: [1] and [1]
        //2 appears in 1 block: [2, 2]
        //we are counting blocks not individual occurrences
        unordered_map<int, int> blockCount;

        for(int i = 0; i < n; i++) {
            //i == 0 checks whether we are at the first index of array 
            //why? bcoz the first element starts a new block 
            //nums[i] != nums[i-1] this checks whether the current element is different from the previous element
            if (i == 0 || nums[i] != nums[i - 1]) {
                blockCount[nums[i]]++;
            }
        }

        //now we need to count how many integers have exactly one block
        int specialCount = 0;
        //range based for loop with structured bindings 
        for(const auto& [num, count] : blockCount) {
            //an integer is special if all its occurrences appear in exactly one contiguous block
            if (count == 1) {
                specialCount++;
            }
        }
        return specialCount;
    }
};

// TC: O(N)
// we iterate through the array to build hash map 
// Then iterate over unique elements in map

// SC: O(K)
// K is distinct elements in nums