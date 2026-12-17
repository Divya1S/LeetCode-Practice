//Iterative
class Solution {
public:
    int numberOfMatches(int n) {
        int matches = 0;

        while(n > 1) { //even
            if (n % 2 == 0) {
                matches += n/2;
                n = n/2;
            }
            else { //odd
                matches += (n-1)/2;
                n = (n-1)/ 2 + 1;
            }
        }

        return matches;
    }
};

// TC: O(logn)
// in each iteration of while loop n is reduced by roughly half

//SC: O(1)

//Optimal
// class Solution {
// public:
//     int numberOfMatches(int n) {
//         return n - 1;
//     }
// };

TC: O(1)
SC: O(1)