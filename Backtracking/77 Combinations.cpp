//Backtracking with Include/Exclude(Take/Skip) recursive pattern
// class Solution {
// public:
//     vector<vector<int>> result; //stores all valid combinations

//     void solve(int start, int &n, int k, vector<int>& temp) {
//         //base case 1: found a valid combination of size k
//         if (k == 0) {
//             result.push_back(temp); //copying combination in result
//             return;
//         }

//         //base case 2: exhausted all numbers from 1 to n without filling k slots 
//         if (start > n) {
//             return;
//         }

//         //include start in the current combination
//         temp.push_back(start);
//         solve(start+1, n, k-1, temp);

//         //backtrack: remove start to restore state before the next choice
//         temp.pop_back();
//         //exclude start and move to next number
//         solve(start+1, n, k, temp);
//     }

//     vector<vector<int>> combine(int n, int k) {
//         vector<int> temp; //holds the current combination being built
//         solve(1, n, k, temp); //start exploring from number 1

//         return result;
//     }
// };

//TC: O(2^n + k * C(n,k))
// Each number has 2 choices (take/skip) creating upto 2^n recursive calls because dead end branches are not pruned early.
// Copying each of the C(n,k) valid combinations into result takes O(k) time 

// SC: O(k * C(n,k))
// storing all C(n,k) combinations each of length k in result

//Optimizing the above code by adding a pruning check:
// class Solution {
// public:
//     vector<vector<int>> result;

//     void solve(int start, int &n, int k, vector<int>& temp) {
//         //base case 1: found a valid combination of size k
//         if (k == 0) {
//             result.push_back(temp);
//             return;
//         }

//         //base case 2: stop if remaining numbers (n - start + 1) are fewer than needed
//         //this also automatically handles the 'start > n' case
//         if (n - start + 1 < k) {
//             return;
//         }

//         //include start
//         temp.push_back(start);
//         solve(start+1, n, k-1, temp);

//         //backtrack
//         temp.pop_back();

//         //exclude start
//         solve(start+1, n, k, temp);
//     }

//     vector<vector<int>> combine(int n, int k) {
//         vector<int> temp; 
//         solve(1, n, k, temp); 

//         return result;
//     }
// };

// TC: O(k * C(n,k))
// Dead end branches are cut off immediately so the work is proportional to generating and copying the C(n,k) valid combinations.

// Aux Space: O(n) for recursion stack and temp of size k 

//For-Loop Backtracking
class Solution {
public:
    vector<vector<int>> result;

    void solve(int start, int &n, int k, vector<int>& temp) {
        //base case: combination of size k is complete
        if (k == 0) {
            result.push_back(temp); //O(k) copy
            return;
        }
        
        //try each candidate from start to n
        for(int i = start; i <= n; i++) {
            temp.push_back(i); //choose i
            solve(i+1, n, k-1, temp); //expore further with remaining elements
            temp.pop_back(); //backtrack to try next candidate
        }
    }

    vector<vector<int>> combine(int n, int k) {
        vector<int> temp; 
        solve(1, n, k, temp); 

        return result;
    }
};

// TC: O(k * C(n,k))
// SC: O(k * C(n, k))