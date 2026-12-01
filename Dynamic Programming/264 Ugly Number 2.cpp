//Brute Force
//Using ordered set
//ordered set keeps elements in ascending sorted order and ignores duplicate values.
// class Solution {
// public:
//     int nthUglyNumber(int n) {
//         set<long> uglySet;

//         //insert 1 as starting point as 1 is the 1st ugly number
//         uglySet.insert(1);

//         //curr is the variable used to store the current ugly number being processed
//         long curr = 1;

//         for (int i = 0; i < n; i++) {

//             //uglySet.begin() returns an iterator (pointer) to the smallest elemnet in the set which is at the beginning
//             //* dereferences it to get the actual value and store it in curr
//             curr = *uglySet.begin();

//             //remove that smallest element from the set so we don't pick it again in the next iteration
//             uglySet.erase(uglySet.begin());

//             uglySet.insert(curr * 2);
//             uglySet.insert(curr * 3);
//             uglySet.insert(curr * 5);

//         }

//         //After n iterations curr holds the n-th ugly number 
//         //convert it safely from 'long' back to 'int' to match the function's return type
//         return static_cast<int>(curr);
//     }
// };

// TC: O(nlogn)
// the loop runs n times 
// in each iteration we erase 1 element and insert up to 3 elements 
// since the set holds at most O(n) elements each insert and erase operation takes O(logn) time 

// SC: O(n)
// In each iteration the set grows by at most 2 elements (1 removed up to 3 added) so it it stores 2n + 1 elements

//Optimal Solution
//Dynamic Programming 
class Solution {
public:
    int nthUglyNumber(int n) {
        vector<int> t(n+1);
        //t[i] = ith Ugly number 
        //we will return t[n] = nth ugly number 

        t[1] = 1; //1st Ugly number 

        int i2;
        int i3; 
        int i5;

        //initially i2, i3, i5 ugly number point to 1 that is the 1st Ugly number
        i2 = i3 = i5 = 1;

        for (int i = 2; i <= n; i++) {
            int i2UglyNum = t[i2] * 2;
            int i3UglyNum = t[i3] * 3;
            int i5UglyNum = t[i5] * 5;

            int minUglyNum = min({i2UglyNum, i3UglyNum, i5UglyNum});

            t[i] = minUglyNum;

            if(minUglyNum == i2UglyNum) {
                i2++;
            }

            if(minUglyNum == i3UglyNum) {
                i3++;
            }

            if(minUglyNum == i5UglyNum) {
                i5++;
            }
        }

        return t[n];
    }
};

// TC: O(n)
// for loop runs n - 1 times from 2 to n and every operation inside the loop takes constant time 

// SC: O(n)
// The vector<int> t(n+1) stores n + 1 integers