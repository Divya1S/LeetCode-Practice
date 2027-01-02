// The API isBadVersion is defined for you.
// bool isBadVersion(int version);

// class Solution {
// public:
//     int firstBadVersion(int n) {
//         int res = 0;
//         for (int i = 30; i >= 0; i--) {
//             res |= 1 << i;
//             if (isBadVersion(res))
//                 res ^= 1 << i;
//         }

//         return res + 1;
//     }
// };

//Binary Search
class Solution {
public:
    int firstBadVersion(int n) {
        int low = 1;
        int high = n;
        int result = -1;

        while (low <= high) {
            int mid = low + (high - low)/2;
            if(isBadVersion(mid)) {
                result = mid;
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        }
        return result;
    }
};

// TC: O(logn)
// SC: O(1)