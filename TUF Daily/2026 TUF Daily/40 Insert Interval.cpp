//Brute Force - TLE
// class Solution {
// public:
//     vector<vector<int>> insertNewInterval(vector<vector<int>>& Intervals, vector<int>& newInterval) {
//         int i = 0;

//         while (i < Intervals.size()) {
//             if(Intervals[i][1] < newInterval[0]) {
//                 i++;
//             } else if(Intervals[i][0] > newInterval[1]) {
//                 Intervals.insert(Intervals.begin() + i, newInterval);
//                 return Intervals;
//             } else {
//                 //overlap: merge and erase the intervals which were merged 
//                 newInterval[0] = min(newInterval[0], Intervals[i][0]);
//                 newInterval[1] = max(newInterval[1], Intervals[i][1]);
//                 Intervals.erase(Intervals.begin() + i);
//             }
//         }

//         Intervals.push_back(newInterval);
//         return Intervals;
//     }
// };

// Intervals.begin() + i points to the person at position i 
// erase() removes that person from the line and every behind them takes one step forward to close the gap 

// TC: O(N^2)
// //calling erase() inside arr takes O(N) 
// in worst case when newInterval overlaps with every interval we erase N times leading to O(N^2) time complexity
// SC: O(1)

//Optimal
class Solution {
public:
    vector<vector<int>> insertNewInterval(vector<vector<int>>& Intervals, vector<int>& newInterval) {
        int i = 0;
        int n = Intervals.size();
        vector<vector<int>> result;

        // Add all intervals ending before newInterval starts
        while (i < n && Intervals[i][1] < newInterval[0]) {
            result.push_back(Intervals[i]);
            i++;
        }

        //Merge all overlapping intervals with newInterval
        while (i < n && Intervals[i][0] <= newInterval[1]) {
            newInterval[0] = min(newInterval[0], Intervals[i][0]);
            newInterval[1] = max(newInterval[1], Intervals[i][1]);
            i++;
        }
        result.push_back(newInterval);

        //Add all remaining intervals
        while (i < n) {
            result.push_back(Intervals[i]);
            i++;
        }

        return result;
    }
};

// TC: O(N)
// even though there are 3 while loops each Intervals is processes exactly once 

// SC: O(N)