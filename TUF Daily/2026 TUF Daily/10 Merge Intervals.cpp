//sorting and 2 pass 
// class Solution {
// public:
//     vector<vector<int>> mergeIntervals(vector<vector<int>>& arr) {
//         int n = arr.size();
//         sort(arr.begin(), arr.end());

//         vector<vector<int>> ans;

//         for(int i = 0; i < n; i++) {
//             int start = arr[i][0];
//             int end = arr[i][1];

//             if(!ans.empty() && end <= ans.back()[1]) {
//                 continue;
//             }

//             for(int j = i + 1; j < n; j++) {
//                 if (arr[j][0] <= end) {
//                     end = max(end, arr[j][1]);
//                 }
//                 else {
//                     break;
//                 }
//             }

//             ans.push_back({start, end});
//         }

//         return ans;
//     }
// };

// TC: O(nlogn)
// sorting takes O(nlogn)
// despite the nested loops looking O(n^2) it actually run in O(n) time 
// when the inner loop (j) merges intervals from i + 1 utp k-1 it updates end to the maximum end time among all of them then breaks at k 
// bcoz ans.back()[1] now holds the maximum end every intermediate interval from i + 1 to k -1 satisfies end <= ans.back()[1] and its immediately skipped by the continue statement 
// as a result each element is visited at most twice (once when it triggers break, and once when it gets merged) giving roughly 2n operations

//SC: O(n)
// ans arr 

//sorting and one pass 
class Solution {
public:
    vector<vector<int>> mergeIntervals(vector<vector<int>>& arr) {
        int n = arr.size();
        sort(arr.begin(), arr.end());

        vector<vector<int>> ans;

        for(int i = 0; i < n; i++) {
            if (ans.empty() || arr[i][0] > ans.back()[1]) {
                ans.push_back(arr[i]);
            }else {
                ans.back()[1] = max(ans.back()[1], arr[i][1]);
            }
        }
        return ans;
    }
};

// TC: O(nlogn)
// SC: O(n)