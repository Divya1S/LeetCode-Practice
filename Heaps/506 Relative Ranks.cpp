//Sorting with a Hash Map(Index Mapping + sorting)
// class Solution {
// public:
//     vector<string> findRelativeRanks(vector<int>& score) {
//         int n = score.size();
//         vector<string> result(n); //this is of type string bcoz our output answer contains string
//         unordered_map<int, int> mp; //{score, original index(athelete)}

//         //storing scores and original indices in map
//         for (int i = 0; i < n; i++) {
//             //this stores the score as the key and its original index as the value
//             //when i = 0; mp[0] = 0
//             //when i = 1; mp[3] = 1
//             //when i = 2; mp[8] = 2
//             //when i = 3; mp[9] = 3
//             //when i = 4; mp[4] = 4
//             //Now map looks like:
//             // mp = {
//             //     10 : 0,
//             //     3 : 1,
//             //     8 : 2,
//             //     9, 3, 
//             //     4, 4
//             // }
//             //that is map remembers the original index of every athlete 
//             mp[score[i]] = i;
//         }

//         //greater<int>() sorts the scores in descending order
//         //here the original order has changed, but our map still remembers the original positions
//         //eg: score = [10, 9, 8, 4, 3]
//         sort(score.begin(), score.end(), greater<int>());

//         //Iterate through the sorred array
//         //eg: score = [10, 9, 8, 4, 3]
//         for (int i = 0; i < n; i++) {
//             if (i == 0) {
//                 //we use map to find the athlete's original index
//                 int athlete = mp[score[i]];
//                 //we store "Gold Medal" at athlete's original index
//                 result[athlete] = "Gold Medal";
//             } else if (i == 1) {
//                 int athlete = mp[score[i]];
//                 result[athlete] = "Silver Medal";
//             } else if (i == 2) {
//                 int athlete = mp[score[i]];
//                 result[athlete] = "Bronze Medal";
//             } else {
//                 //again we use map to find athlete's original index
//                 //why i + 1 ? bcoz array indexing starts from 0 but ranking start form 1
//                 //why to_string(), bcoz result is a vector<string> so we need to convert the integer rank into a string
//                 int athlete = mp[score[i]];
//                 result[athlete] = to_string(i + 1);
//             }
//         }
//         //["Gold Medal", "5", "Bronze Medal", "Silver Medal", "4"]
//         return result;
//     }
// };

// TC: O(nlogn)
// building the hash map: O(n) on avg
// sorting: O(nlogn)
// assign ranks: O(n)

// SC: O(n)
// hash map: O(n)
// sorting stack: O(logn)
// result array: O(n)

//Priority Queue (Heap)
// class Solution {
// public:
//     vector<string> findRelativeRanks(vector<int>& score) {
//         int n = score.size();
//         vector<string> result(n);

//         //max - heap(by default)
//         //pq is the ds where element with highest priority is available first
//         //we store 2 things {score, original index}
//         priority_queue<pair<int, int>> pq; 

//         //insert all scores into pq
//         //eg:
//         // {10, 0}
//         // {3, 1}
//         // {8, 2}
//         // {9, 3}
//         // {4, 4}
//         for (int i = 0; i < n; i++) {
//             pq.push({score[i], i});
//         }

//         //the rank represents the current athlete's position
//         int rank = 1;

//         //while pq is not empty
//         while(!pq.empty()) {
//             //pq.top() returns pair with highest priority
//             //{score, original_index}
//             //pq.top().second gets the second value of pair
//             //we need idx to remember where this athlete originally appeared 
//             int idx = pq.top().second;
//             pq.pop();

//             if(rank == 1) {
//                 result[idx] = "Gold Medal";
//             } else if (rank == 2) {
//                 result[idx] = "Silver Medal";
//             } else if (rank == 3) {
//                 result[idx] = "Bronze Medal";
//             } else {
//                 result[idx] = to_string(rank);
//             }
//             //increment the rank by 1 this ensures that every athlete receives the correct ranking
//             rank++;
//         }

//         return result;
//     }
// };

//TC: O(nlogn)
// building the max heap: O(nlogn) (n push operations at O(logn) each)
// extracting elements & assigning ranks: O(nlogn) (n pop operations at O(logn))

// SC: O(n)
// pq: O(n)
// result arr: O(n)

//Counting Sort(Bucket Array)
class Solution {
public:
    vector<string> findRelativeRanks(vector<int>& score) {
        int n = score.size();
        vector<string> result(n);

        //max_element finds the largest element in range
        //it returns iterator pointing to largest element 
        //* before max_element dereferences that iterator to get actual value
        //we need max_score as we are going to create an array whose indices range from 0 to max_score
        int max_score = *max_element(score.begin(), score.end());

        //create a lookup array
        //the indices represent max score 
        //If the maximum score is 10, we need indices:
        //0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
        vector<int> arr(max_score + 1, -1);

        //We iterate through the original score array.
        //score = [10, 3, 8, 9, 4];
        for (int i = 0; i < n; i++) {
            //original index: i = 0, arr[score[0]]
            //score[0] = 10, arr[10] = 0
            //Use the athlete's score as the index.
            //Store the athlete's original index at that position.
            arr[score[i]] = i;
        }

        //We create a variable rank to track the current athlete's position.
        int rank = 1;

        //Traverse the lookup array from highest to lowest score
        //Why are we traversing backwards?
        //Because a higher score means a better rank.
        for (int s = max_score; s >= 0; s--) {
            //Check whether an athlete has the current score
            if(arr[s] != -1) {
                //Find the original index of the athlete
                //This tells us that the athlete with score 10 originally appeared at index 0.
                int athelete = arr[s];

                if(rank == 1) {
                    result[athelete] = "Gold Medal";
                } else if (rank == 2) {
                    result[athelete] = "Silver Medal";
                } else if (rank == 3) {
                    result[athelete] = "Bronze Medal";
                } else {
                    result[athelete] = to_string(rank);
                }
                rank++; //increment the rank by 1
            }
        }
        return result;
    }
};

// n is the number of athletes and M is max_score
// TC: O(n + M)
// finding max_score: O(n)
// initializing arr: O(M)
// populating arr: O(n)
// iterating backward and assigning ranks: O(M)

// SC: O(M)
// counting arr: O(M)
// result arr: O(n)