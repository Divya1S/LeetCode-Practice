//Brute Force Approach using unordered_map
// class Solution {
// public:
//     int singleNumber(vector<int>& nums) {
//         int n = nums.size();

//         unordered_map<int, int> mp; //{nums[i], freq}

//         for(int i = 0; i < n; i++) {
//             mp[nums[i]]++;
//         }

//         for (auto& it : mp) {
//             if(it.second == 1) {
//                 return it.first;
//             }
//         }

//         return -1;
//     }
// };

// TC: O(n) avg case and O(n^2) worst case 
// 1st loop iterates through nums and takes O(1) on avg and O(n) in rare worst case frror each insertion/lookup 
// 2nd loop iterates over unique elements in mp which is roughly (n+1/2) = O(n)

// SC: O(n)
// unordered_map: stores (n+1/2) entries which simplifies to O(n) space

//Optimal Approach: 
class Solution {
public:
    int singleNumber(vector<int>& nums) {
        int n = nums.size();

        int result = 0;
        for(int i = 0; i < n; i++) {
            result ^= nums[i];
        }

        return result;
    }
};

// TC: O(n)
// loop runs from 0 to n - 1 
// does single const-time bitwise XOR operation 
// SC: O(1)