857. Minimum multiplications to reach end
Given start, end, and an array arr of n numbers. At each step, the start is multiplied by any number in the array and then a mod operation with 100000 is done to get the new start.

Find the minimum steps in which the end can be achieved starting from the start. If it is not possible to reach the end, then return -1.

Example 1:
Input: arr = [2, 5, 7], start = 3, end = 30

Output: 2

Explanation: 

Step 1: 3*2 = 6 % 100000 = 6 

Step 2: 6*5 = 30 % 100000 = 30

Therefore, in minimum 2 multiplications, we reach the end number which is treated as a destination node of a graph here.

Example 2:
Input: arr = [3, 4, 65], start = 7, end = 66175

Output: 4

Explanation: 

Step 1: 7*3 = 21 % 100000 = 21 

Step 2: 21*3 = 63 % 100000 = 63 

Step 3: 63*65 = 4095 % 100000 = 4095 

Step 4: 4095*65 = 266175 % 100000 = 66175

Therefore, in minimum 4 multiplications we reach the end number which is treated as a destination node of a graph here.

//BFS for finding shortest path in an unweighted graph
class Solution{
public:
    int minimumMultiplications(vector<int> &arr,
                               int start, int end) {
        if (start == end) return 0;

        constexpr int MOD = 100000;

        //dist stores the minimum number of multiplication steps required to reach each number form start 
        vector<int> dist(MOD, -1);

        queue<pair<int, int>> q; //{node, steps}
        //1st val: Current number (node)
        //2nd val: Num of multiplication steps taken to reach it 

        dist[start] = 0;
        // q.emplace(start, 0); this is equivalent to writing 
        q.push({start, 0});

        //start BFS
        while(!q.empty()) {
            auto [node, steps] = q.front();
            q.pop();

            //try every multiplication possiblity
            for (int factor : arr) {
                int next = (1LL * node * factor) % MOD;

                if (dist[next] == -1) {
                    //check if we reached destination
                    if(next == end) return steps + 1;
                    //mark the number as visited
                    dist[next] = steps + 1;
                    //we push the newly discovered number into the queue 
                    q.push({next, steps + 1});
                }
            }
        }

        return -1;
    }
};

// M= 100000 (the modulo value, representing the num of possible states from 0 to 99999) and N of size of arr

// TC: O(M * N)
// each of M possible numbers is pushed in queue at most once, for each popped number, we iterate through N elements in arr 

// SC: O(M)
// dist arrray takes M space and que can hold at most M elements in worst case
