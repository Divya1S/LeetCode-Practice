//Sorting + Greedy 
// class Solution {
// public:
//     long long maxProduct(vector<int>& nums) {
//         long long n = nums.size();
//         sort(nums.begin(), nums.end());

//         long long p1 = abs(1LL * nums[0] * nums[1]);
//         long long p2 = abs(1LL * nums[n-1] * nums[n-2]);
//         long long p3 = abs(1LL * nums[0] * nums[n-1]);

//         return max({p1, p2, p3}) * 100000LL;
//     }
// };

// TC: O(nlogn)

// SC: O(logn) aux stack space used

//Single Pass Greedy 
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long n = nums.size();

        long long largest = INT_MIN;
        long long secondLargest = INT_MIN;

        for (int i = 0; i < n; i++) {
            if(abs(nums[i]) > largest) {
                secondLargest = largest;
                largest = abs(nums[i]);
            } 
            else if (abs(nums[i]) > secondLargest) {
                secondLargest = abs(nums[i]);
            }
        }

        return 1LL * largest * secondLargest * 1e5;
    }
};

// TC: O(n)
// single pass

// SC: O(1)