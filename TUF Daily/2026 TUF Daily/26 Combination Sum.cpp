//Backtracking(pick/skip)
// class Solution {
// private:
//     void findCombination(int idx, int target, vector<int>& arr, vector<vector<int>>& ans, vector<int>& ds) {
//         // Base case: if we have traversed the entire array
//         if (idx == arr.size()) {
//             if (target == 0) {
//                 ans.push_back(ds); 
//             }
//             return;
//         }
        
//         // Pick the current element (only if it doesn't exceed the remaining target)
//         if (arr[idx] <= target) {
//             ds.push_back(arr[idx]);
//             // Stay at the same index 'idx' because we can reuse the same element
//             findCombination(idx, target - arr[idx], arr, ans, ds);
//             ds.pop_back(); // Backtrack
//         }
        
//         // Skip the current element and move to the next index
//         findCombination(idx + 1, target, arr, ans, ds);
//     }

// public:
//     vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
//         vector<vector<int>> ans;
//         vector<int> ds;
        
//         // Start the recursion from the 0th index
//         findCombination(0, target, candidates, ans, ds);
        
//         return ans;
//     }
// };

// TC: O(2^t * k) 
// Here t represents the target value and k is the avg length of valid combinations.
// TC is exponential coz the algo explores all combinations, taking 2 choices at each step (pick and not pick)
// The same ele can be picked multiple times up to the target sum.
// Copying each valid combination into the answer list adds the *k factor.

// SC: O(k * x)
// x: is no. of valid combinations generated
// k: is the average length 
// This space is required to store the ans comnbinations inside the 2D array 
// The aux space for recursion call stack would be roughly O(t) in worst case where an element of value 1 is repeatedly subtracted from the target.

//Optimal Backtracking(sorting for branch pruning + early stopping)
class Solution {
private:
    void findCombination(int idx, int target, const vector<int>& arr, vector<vector<int>>& ans, vector<int>& ds) {
        //valid combination found
        if (target == 0) {
            ans.push_back(ds);
            return;
        }

        //pruning & boundary check
        //stop if we have checked all elements or 
        //if the current element exceeds the remaining target 
        //bcoz array is sorted all subsequent elements will also exceed 'target'
        if(idx == arr.size() || arr[idx] > target) {
            return;
        }

        //include arr[idx] in the curr combination
        ds.push_back(arr[idx]);
        //pass idx (not idx + 1) becoz the same element can be reused unlimited times
        findCombination(idx, target - arr[idx], arr, ans, ds);

        //Backtrack: remove the last added element before exploring the next branch
        ds.pop_back();

        //exclude or skip arr[idx] and move to the next candidate
        findCombination(idx + 1, target, arr, ans, ds);
    }

public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        //sort candidates to enable early pruning when arr[idx] > target
        sort(candidates.begin(), candidates.end());

        //stores all valid combinations
        vector<vector<int>> ans;

        //tracks the current combination being built
        vector<int> ds;

        findCombination(0, target, candidates, ans, ds);

        return ans;
    }
};

// N = number of elements in candidates array
// T = target
// M = is the smallest element in candidates array
// k = average length of each valid combination
// TC: O(2^T/M * k)
// in worst case you can pick the smallest element M up to T/M times 
// creating a recursion tree of depth T/M with 2 choices (pick or skip) at each step 
// copying a valid combination ds into ans takes O(k) time. 
// the initial sort takes O(NlogN) which is dominated by the exponential backtracking

// SC: O(T/M) aux space 
// The recursion stack and the temporary vector ds can grow up to max depth of T/M
// Including the output ans the total space is O(k * X)
// X = total number of valid combinations