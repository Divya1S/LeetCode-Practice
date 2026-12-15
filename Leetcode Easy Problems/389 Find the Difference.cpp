//using unordered map
// class Solution {
// public:
//     char findTheDifference(string s, string t) {
//         unordered_map<char, int> mp;

//         for(char &ch : s) {
//             mp[ch]++;
//         }

//         for(char &ch : t) {
//             mp[ch]--;
//             if(mp[ch] < 0) {
//                 return ch;
//             }
//         }

//         return 'x'; //flow will never come here 
//     }
// };

// TC: O(N)
// SC: O(N)

//ASCII Sum Difference
// class Solution {
// public:
//     char findTheDifference(string s, string t) {
//         int sum = 0;

//         for(char &ch : t) {
//             sum += ch;
//         }

//         for(char &ch : s) {
//             sum -= ch;
//         }

//         return (char)(sum);
//     }
// };

// TC: O(N) 
// SC: O(1)

//Using Bit Manipulation (XOR):
class Solution {
public: 
    char findTheDifference(string s, string t) {
        char res = 0;

        for(char &ch : s) {
            res ^= ch;
        }

        for(char &ch : t) {
            res ^= ch;
        }

        return res;
    }
};

// TC: O(N)
// SC: O(1)