//Brute Force - TLE 
// class Solution {
// public:
//     int minimumAverageDifference(vector<int>& nums) {
//         int n = nums.size();
//         long long minDiff = LLONG_MAX;
//         int minIdx = 0;

//         for (int i = 0; i < n; i++) {
//             //firstSum 
//             long long firstSum = 0;
//             for (int j = 0; j <= i; j++) {
//                 firstSum += nums[j];
//             }
            
//             //lastSum
//             long long lastSum = 0;
//             for(int j = i + 1; j < n; j++) {
//                 lastSum += nums[j];
//             }

//             long long avgFirstSum = (firstSum / (i + 1));

//             long long avgLastSum = (i == n - 1) ? 0 : (lastSum / (n-i-1));

//             long long diff = abs(avgFirstSum - avgLastSum);

//             if (diff < minDiff) {
//                 minDiff = diff;
//                 minIdx = i;
//             }
//         }
//         return minIdx;
//     }
// };

// TC: O(n^2)
// The outer loop runs n times 
// Inside each iteration the first inner loop runs i + 1 times and second runs n - i - 1 times total n additions per iteration 

// SC: O(1)

//Running Prefix Sum
class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        long long minDiff = LLONG_MAX;
        int minIdx = 0;

        long long totalSum = 0;
        for (int i = 0; i < n; i++) {
            totalSum += nums[i];
        }

        long long leftSum = 0;
        long long rightSum = 0;

        for (int i = 0; i < n; i++) {
            leftSum += nums[i];
            rightSum = totalSum - leftSum;

            int n1 = i + 1;
            int n2 = n - n1;

            long long avgLeft = leftSum / n1;
            long long avgRight = (i == n - 1) ? 0 : (rightSum/n2);

            long long diff = abs(avgLeft - avgRight);

            if(diff < minDiff) {
                minDiff = diff;
                minIdx = i;
            }
        }

        return minIdx;
    }
};

// TC: O(n)
// two linear passes 
// SC: O(1)