class Solution {
public:
    bool canAttendMeetings(vector<vector<int>>& intervals) {
        //sorting the meetings according to their startimg times
        sort(intervals.begin(), intervals.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });

        for (size_t i = 1; i < intervals.size(); ++i) {
            if (intervals[i][0] < intervals[i - 1][1]) {
                return false;
            }
        }

        return true;
    }
};

// TC: O(nlogn) + O(n)
// SC: O(logn)