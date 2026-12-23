//Binary Search + Sorting
// class Solution {
// public:
//     //A pair<int, int> stores two integer values together
//     typedef pair<int, int> P; //{number of soldiers, row index}
    
//     //binarSearch function calculates the number of soilders(1s) in a particular row
//     //arr: the current row of the matrix
//     //l: starting index of the search 
//     //r: ending index of the search
//     //eg:
//     // arr = {1, 1, 0, 0, 0};
//     // l = 0;
//     // r = 4;
//     //We want to find the position of the last 1.
//     // Why? Because the row is sorted, all soldiers (1s) appear before civilians (0s).
//     int binarySearch(vector<int>& arr, int l, int r) {
//         //result variable stores the index of the last 1 we have found.
//         //why -1? bcoz there might be no 1s in the row
//         //eg: arr = {0, 0, 0, 0, 0};
//         int result = -1;
//         //mid variable stores the middle index during binary search.
//         int mid;

//         while(l <= r) {
//             mid = l + (r-l)/2;

//             //we check whether the middle element is 1
//             if(arr[mid] == 1) {
//                 result = mid; //if middle element is 1 we store its index in result
//                 //But are we finished?
//                 //No! there might be more 1s on the right side 
//                 l = mid + 1; //we move to right half to search for more 1s (we need index of last 1)
//             } else { //what happens if the middle element is 0
//                 r = mid - 1; //we move to the left half
//                 //why? Because the array is sorted like this: {1, 1, 1, 0, 0, 0}
//                 //Once we find a 0, all elements to its right will also be 0.
//                 //Therefore, we do not need to search the right side.
//             }
//         }
//         //This returns the total number of soldiers.
//         //Why are we adding 1?
//         //Because array indices start from 0, but the number of elements starts from 1.
//         //eg: arr = {1, 1, 0, 0, 0};
//         //The last 1 is at index 1.
//         return result + 1;
//     }

//     //This function takes two arguments:
//     // - mat = The complete matrix.
//     // - k = How many weakest rows we need to return.
//     vector<int> kWeakestRows(vector<vector<int>>& mat, int k) {
//         int m = mat.size();
//         int n = mat[0].size();

//         //We create a vector that stores pairs.
//         //{number of soldiers, row index}
//         // countOnes = {
//         //     {2, 0},
//         //     {4, 1},
//         //     {1, 2}
//         // };
//         // This means:
//         // - Row 0 has 2 soldiers.
//         // - Row 1 has 4 soldiers.
//         // - Row 2 has 1 soldier.
//         vector<P> countOnes; 

//         //Loop through every row
//         for (int row = 0; row < m; row++) {

//             //mat[row] = gets the current row 
//             //0 = starting index 
//             //n-1 = ending index
//             //eg:
//             //row = 0;
//             // mat[row] = {1, 1, 0, 0, 0};
//             //starting index = 0
//             //ending index = 4
//             //function call becomes: 
//             //binarySearch({1, 1, 0, 0, 0}, 0, 4)
//             //It returns:
//             //num_of_ones = 2;
//             //So, we know row 0 contains two soldiers.
//             int num_of_ones = binarySearch(mat[row], 0, n-1);
//             // countOnes = {
//             //     {2, 0},
//             //     {4, 1},
//             //     {1, 2},
//             //     {2, 3},
//             //     {5, 4}
//             // };
//             countOnes.push_back({num_of_ones, row});
//         }
        
//         //this sorts the pair in ascending order (using first element first)
//         sort(countOnes.begin(), countOnes.end());
//         //After sorting
//         // countOnes = {
//         //     {1, 2},
//         //     {2, 0},
//         //     {2, 3},
//         //     {4, 1},
//         //     {5, 4}
//         // };
//         //sorting automatically handles the tie-breaking condition

//         vector<int> result(k);

//         //fill the result vector
//         for (int i = 0; i < k; i++) {
//             result[i] = countOnes[i].second; //gets the second pair, that is row index 
//         }

//         //result = {2, 0, 3};
//         return result;
//     }
// };

// m = number of rows 
// n = number of cols

// TC: O(mlogn + mlogm)
// binary search per row: Runs m times on arrays of length n : O(mlogn)
// sorting 'countOnes': sort m pairs, O(mlogm)
// building result: loops k times, O(k)

// SC: O(m)
// 'countOnes' arr: O(m)
// sorting stack: O(logm)
// result vector: O(k)

//Using Priority Queue (Heaps)
class Solution {
public:
    //A pair<int, int> stores two integer values together
    typedef pair<int, int> P; //{number of soldiers, row index}
    
    //binarSearch function calculates the number of soilders(1s) in a particular row
    //arr: the current row of the matrix
    //l: starting index of the search 
    //r: ending index of the search
    //eg:
    // arr = {1, 1, 0, 0, 0};
    // l = 0;
    // r = 4;
    //We want to find the position of the last 1.
    // Why? Because the row is sorted, all soldiers (1s) appear before civilians (0s).
    int binarySearch(vector<int>& arr, int l, int r) {
        //result variable stores the index of the last 1 we have found.
        //why -1? bcoz there might be no 1s in the row
        //eg: arr = {0, 0, 0, 0, 0};
        int result = -1;
        //mid variable stores the middle index during binary search.
        int mid;

        while(l <= r) {
            mid = l + (r-l)/2;

            //we check whether the middle element is 1
            if(arr[mid] == 1) {
                result = mid; //if middle element is 1 we store its index in result
                //But are we finished?
                //No! there might be more 1s on the right side 
                l = mid + 1; //we move to right half to search for more 1s (we need index of last 1)
            } else { //what happens if the middle element is 0
                r = mid - 1; //we move to the left half
                //why? Because the array is sorted like this: {1, 1, 1, 0, 0, 0}
                //Once we find a 0, all elements to its right will also be 0.
                //Therefore, we do not need to search the right side.
            }
        }
        //This returns the total number of soldiers.
        //Why are we adding 1?
        //Because array indices start from 0, but the number of elements starts from 1.
        //eg: arr = {1, 1, 0, 0, 0};
        //The last 1 is at index 1.
        return result + 1;
    }

    //This function takes two arguments:
    // - mat = The complete matrix.
    // - k = How many weakest rows we need to return.
    vector<int> kWeakestRows(vector<vector<int>>& mat, int k) {
        int m = mat.size();
        int n = mat[0].size();

        //max - heap
        priority_queue<P> pq; 

        //Loop through every row
        for (int row = 0; row < m; row++) {

            //mat[row] = gets the current row 
            //0 = starting index 
            //n-1 = ending index
            //eg:
            //row = 0;
            // mat[row] = {1, 1, 0, 0, 0};
            //starting index = 0
            //ending index = 4
            //function call becomes: 
            //binarySearch({1, 1, 0, 0, 0}, 0, 4)
            //It returns:
            //num_of_ones = 2;
            //So, we know row 0 contains two soldiers.
            int num_of_ones = binarySearch(mat[row], 0, n-1);
            pq.push({num_of_ones, row});

            if(pq.size() > k) {
                pq.pop();
            }
        }

        vector<int> result(k);

        //fill the result vector
        int j = k - 1;
        while(!pq.empty()) {
            P temp = pq.top(); //P -> pair{no of soilders, row index}
            pq.pop();

            result[j] = temp.second;
            j--;
        }

        //result = {2, 0, 3};
        return result;
    }
};

// TC: O(mlogn + mlogk)
// binary search per row: Runs m times on arrays of length n : O(mlogn)
// pq: O(mlogk)
// building result: loops k times, O(k)

// SC: O(m)
// 'countOnes' arr: O(m)
//pq: O(k)
// result vector: O(k)