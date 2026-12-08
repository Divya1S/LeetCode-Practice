//Brute Force: - TLE
// class Solution {
// public:
//     int matchPlayersAndTrainers(vector<int>& players, vector<int>& trainers) {

//         int n = players.size();
//         int m = trainers.size();

//         vector<bool> used(m, false);

//         int ans = 0;

//         function<void(int, int)> solve = [&](int i, int count) {

//             // All players have been considered
//             if (i == n) {
//                 ans = max(ans, count);
//                 return;
//             }

//             // Option 1: Do not match the current player
//             solve(i + 1, count);

//             // Option 2: Try matching with every available trainer
//             for (int j = 0; j < m; j++) {

//                 if (!used[j] && players[i] <= trainers[j]) {

//                     // Mark trainer as used
//                     used[j] = true;

//                     // Move to the next player
//                     solve(i + 1, count + 1);

//                     // Backtrack: make trainer available again
//                     used[j] = false;
//                 }
//             }
//         };

//         solve(0, 0);

//         return ans;
//     }
// };
// TC: O(m + 1)^n
// SC: O(n + m)

//Optimal Approach
//Two pointer approach (with sorting of arrays)
class Solution {
public:
    int matchPlayersAndTrainers(vector<int>& players, vector<int>& trainers) {

        sort(players.begin(), players.end());
        sort(trainers.begin(), trainers.end());

        int n = players.size();
        int m = trainers.size();

        int iptr = 0; //Player pointer 
        int jptr = 0; //Trainer pointer

        while(iptr < n && jptr < m) {
            if (players[iptr] <= trainers[jptr]) {
                iptr++; //match the player with this trainer
            }
            jptr++; //
        }

        return iptr; //move to next trainer
    }
};

// TC: O(nlogn + mlogm)
// sort players and sort trainers 
// two pointer traversal: O(n + m)

// SC: O(1)

//Why greedy approach work?
// Main idea is:
// Always try to match the weakest player with the weakest trainer who can train them.