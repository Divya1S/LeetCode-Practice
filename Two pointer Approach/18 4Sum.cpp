//Brute Force (4 nested loops + ordered set) for deduplication  - TLE
//Idea:
// Generate every possible combination of 4 distinct indices (i, j, k, l)
// Whenever their sum matches target, sort 4-element vector and insert it into a set so duplicate quadrupltes are automatically discarded 

// class Solution {
// public:
//     vector<vector<int>> fourSum(vector<int>& nums, int target) {
//         int n = nums.size();
//         set<vector<int>> uniqueQuads;

//         for(int i = 0; i < n; i++) {
//             for (int j = i + 1; j < n; j++) {
//                 for (int k = j + 1; k < n; k++) {
//                     for (int l = k + 1; l < n; l++) {
//                         long long sum = (long long)nums[i] + nums[j] + nums[k] + nums[l];
//                         if (sum == target) {
//                             vector<int> temp = {nums[i], nums[j], nums[k], nums[l]};
//                             sort(temp.begin(), temp.end());
//                             uniqueQuads.insert(temp);
//                         }
//                     }
//                 }
//             }
//         }

//         return vector<vector<int>>(uniqueQuads.begin(), uniqueQuads.end());
//     }
// };

// TC: O(N^4logK) 
// 4 nested loops check quads and each valid insertion in set takes O(logK)(sorting 4 elements)

// SC: O(K) space for set

//Better Approach: (3 nested loops + hashing(unordered_set))
//Idea:
//Core idea is to eliminate the 4th loop using relation: fourth = target - (nums[i] + nums[j] + nums[k])
// class Solution {
// public:
//     vector<vector<int>> fourSum(vector<int>& nums, int target) {
//         int n = nums.size();
//         set<vector<int>> uniqueQuads;

//         for(int i = 0; i < n; i++) {
//             for (int j = i + 1; j < n; j++) {
//                 unordered_set<long long> seen;
//                 for (int k = j + 1; k < n; k++) {
//                     long long sum = (long long)nums[i] + nums[j] + nums[k];
//                     long long fourth = (long long)target - sum;

//                     if (seen.find(fourth) != seen.end()) {
//                         vector<int> temp = {nums[i], nums[j], nums[k], (int)fourth};
//                         sort(temp.begin(), temp.end());
//                         uniqueQuads.insert(temp);
//                     }
//                     seen.insert(nums[k]);
//                 }
//             }
//         }

//         return vector<vector<int>>(uniqueQuads.begin(), uniqueQuads.end());
//     }
// };

// TC: O(N^3logK) avg time 
// 3 nested loops + sort

// SC: O(N + K)
// O(N) for seen
// O(K) for uniqueQuads

//Optimal (Sorting + Two Pointers)
// Idea:
// 1. Sort the array first so identical elements sit adjacenct to one another 
// 2. Fix the first two numbers with loops i and j (skipping repeats) 
// 3. Then use two converging pointers (left = j + 1) and (right = n - 1) to find the remaining pair in linear time 
// 4. Skipping duplicate values directly at all 4 pointers removes the need for any external hash set or deduplication set 

class Solution {
public:
    vector<vector<int>> fourSum(vector<int>& nums, int target) {
        int n = nums.size();
        vector<vector<int>> ans;
        if (n < 4) return ans;

        sort(nums.begin(), nums.end());

        for(int i = 0; i < n-3; i++) {
            //skip duplicate values for the 1st element 
            if(i > 0 && nums[i] == nums[i - 1]) continue;

            for (int j = i + 1; j < n- 2; j++) {
                //skip duplicate values for 2nd element 
                //note: j > i + 1 allows nums[j] == nums[i]
                if(j > i + 1 && nums[j] == nums[j - 1]) continue;

                int left = j + 1;
                int right = n - 1;

                while (left < right) {
                    long long sum = (long long)nums[i] + nums[j] + nums[left] + nums[right];

                    if(sum == target) {
                        ans.push_back({nums[i], nums[j], nums[left], nums[right]});
                        left++;
                        right--;

                        //skip the duplicate values for the 3rd and 4th element 
                        while(left < right && nums[left] == nums[left - 1]) left++;
                        while(left < right && nums[right] == nums[right + 1]) right--;
                    } else if (sum < target) {
                        left++;
                    } else {
                        right--;
                    }
                }
            }
        }

        return ans;
    }
};

// TC: O(N^3)
// It is dominated by: 2 outerloops which takes O(N^2) paired with linear two pointer scan: O(N)
// sorting: O(NlogN)

// SC: O(1)