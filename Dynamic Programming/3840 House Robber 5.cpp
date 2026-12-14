//Simple Recursion - TLE
// class Solution {
// public:
//     long long solve(int i, vector<int>& nums, vector<int>& colors) {
//         int n = nums.size();

//         if(i >= n) return 0;
        
//         //skip the current house
//         long long skip = solve(i + 1, nums, colors);

//         //Rob the current house 
//         long long take;
//         if(i + 1 < n && colors[i] == colors[i+1]) {
//             //same color as next house: must skip i + 1
//             take = nums[i] + solve(i + 2, nums, colors);
//         }else {
//             //different color (or last house): can move to to i + 1
//             take = nums[i] + solve(i + 1, nums, colors);
//         }

//         return max(skip, take);
//     }

//     long long rob(vector<int>& nums, vector<int>& colors) {
//         return solve(0, nums, colors);
//     }
// };

// TC: O(2^n)
// bcoz each house can branch into 2 recursive calls, leading to an exponential number of overlapping subproblems

// SC: O(n)
// for recursion stack which goes up to depth n 

//Recursion with Memoization 
class Solution {
public:
    long long solve(int i, vector<int>& nums, vector<int>& colors, vector<long long>& memo) {
        int n = nums.size();

        if(i >= n) return 0;

        //return cached result if already computed 
        if (memo[i] != -1) return memo[i];
        
        //skip the current house
        long long skip = solve(i + 1, nums, colors, memo);

        //Rob the current house 
        long long take;
        if(i + 1 < n && colors[i] == colors[i+1]) {
            //same color as next house: must skip i + 1
            take = nums[i] + solve(i + 2, nums, colors, memo);
        }else {
            //different color (or last house): can move to to i + 1
            take = nums[i] + solve(i + 1, nums, colors, memo);
        }

        return  memo[i] = max(skip, take);
    }

    long long rob(vector<int>& nums, vector<int>& colors) {
        int n = nums.size();
        vector<long long> memo(n, -1);
        return solve(0, nums, colors, memo);
    }
};

// TC: O(n)
// bcoz each index i from 0 to n - 1 is computed only once and all subsequent lookups take O(1) time 

// SC: O(n)
// consisting of O(n) for the memo array plus O(n) for the recursion call stack