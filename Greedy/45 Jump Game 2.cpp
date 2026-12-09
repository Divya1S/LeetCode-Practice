// //Bottom Up DP
// class Solution {
// public:
//     int jump(vector<int>& nums) {
//         int n = nums.size();

//         //dp[i] will store the MINIMUM jumps needed to reach the end from index i
//         //we will initialize everything to 1000000 (acting as "infinity/ unreachable")
//         vector<int> dp(n , 1000000);

//         //base case: it takes exactly 0 jumps to reach the end if you start at the end
//         dp[n-1] = 0;

//         //Walk backward from the second last index down to index 0
//         for (int i = n-2; i >= 0; i--){

//             //calculate how far we can jump from our current position i
//             //keep min keeps us from looking past the end of the array
//             int end = min((int)nums.size(), i + nums[i] + 1);

//             //Look at every spot j that we can legally land on from i
//             for (int j = i+1; j < end; j++){

//                 //minimum jumps form i will be the best option among:
//                 //1. The best path we have found so far for dp[i]
//                 //2. Taking 1 jump to get to j plus however many jumps it takes from j to the end (1 + dp[j])
//                 dp[i] = min(dp[i], 1 + dp[j]);
//             }
//         }

//         //dp[0] now holds the minimum jumps needed from the very first index to the end
//         return dp[0];
//     }
// };

// TC: O(n^2)
// the outer loop runs n - 1 times 
// in worst case when each nums[i] is large enough to reach the end of the array 
// the inner loop scans all remaining indices up to n 
// doing O(n(n-1)/2) total iterations

// SC: O(n)
// dp vector

//Greedy (Implicit BFS/Sliding Window) 
class Solution {
public:
    int jump(vector<int>& nums) {

        int n = nums.size();

        //l and r: Define the range (window) of indexes we can reach with our CURRENT number of jumps
        int totalMinJumps = 0, l = 0, r = 0;

        //loop keeps running as long as our current windows right boundary r
        //hasn't reached the last index yet
        while (r < n - 1) {

            int farthestIdx = 0; //tracks the absolute furthest index we can reach from the current window

            //Scan through every single index inside our current window [l, r]
            for (int i = l; i <= r; i++){
                //i + nums[i] is how far index i can take us
                //we keep the maximum possible reach found so far
                farthestIdx = max(farthestIdx, i + nums[i]);
            }

            //Moving to the next jump level:
            //The next left boundary starts right after the old right boundary
            l = r + 1;

            //The new right boundary expands to the furthest point we managed to discover
            r = farthestIdx;

            //We just finished exploring a whole window, meaning we made 1 jump
            totalMinJumps++;
        }

        return totalMinJumps;
    }
};

// TC: O(n)
// Despite the nested for loop inside the while loop the windows [l, r] never overlap because l always advances to r + 1
// Every index in nums is visited at most once 

// SC: O(1)