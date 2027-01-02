//Brute Force(extract and sort)
// class Solution {
// public:
//     int secondHighest(string s) {
//         vector<int> digits;

//         for (char c : s) {
//             if (isdigit(c)) {
//                 digits.push_back(c - '0');
//             }
//         }

//         if(digits.size() < 2) return -1;

//         sort(digits.begin(), digits.end(), greater<int>());

//         int largest = digits[0];
//         int n = digits.size();
//         for(int i = 1; i < n; i++) {
//             if (digits[i] < largest) {
//                 return digits[i];
//             }
//         }

//         return -1;
//     }
// };

// N = len of s
// TC: O(NlogN)
// SC: O(N) to store extracted digits

//Optimal Solution 
class Solution {
public:
    int secondHighest(string s) {
        int firstLargest = -1;
        int secondLargest = -1;

        for (char c : s) {
            if (isdigit(c)) {
                int d = c - '0';

                if(d > firstLargest) {
                    secondLargest = firstLargest;
                    firstLargest = d;
                } else if (d < firstLargest && d > secondLargest) {
                    secondLargest = d;
                }
            }
        }
        return secondLargest;
    }
};

// TC: O(N)
// Single pass 

// SC: O(1)
// two variable keeping track of the firstLargest and secondLargest on run