//Prefix/Suffix Precomputation combined with a Greedy Heap (Priority Queue)
class Solution {
public:
    long long minimumDifference(vector<int>& nums) {
        int N = nums.size(); //3*n
        int n = N/3;

        vector<long long> leftMinSum(N, 0);
        vector<long long> rightMaxSum(N, 0);

        priority_queue<int> maxHeap;
        long long leftSum = 0;
        for (int i = 0; i < 2*n; i++) {
            maxHeap.push(nums[i]);
            leftSum += nums[i];

            if(maxHeap.size() > n) {
                leftSum -= maxHeap.top();
                maxHeap.pop();
            }

            leftMinSum[i] = leftSum;
        }

        priority_queue<int, vector<int>, greater<int>> minHeap;
        long long rightSum = 0;
        for (int i = N-1; i >= n; i--) {
            minHeap.push(nums[i]);
            rightSum += nums[i];

            if(minHeap.size() > n) {
                rightSum -= minHeap.top();
                minHeap.pop();
            }

            rightMaxSum[i] = rightSum;
        }

        long long result = LLONG_MAX;

        for (int i = n-1; i <= 2*n-1; i++) {
            result = min(result, leftMinSum[i] - rightMaxSum[i+1]);
        }

        return result;
    }
};

// N= 3n is the len of nums 
// TC: O(nlogn) or O(NlogN)
// each of the 1st 2 loops runs 2n times 
// each heap push/pop takes O(logn) bcoz heap size never exceeds n + 1
// The final loop takes O(n)

// SC: O(n) or O(N)
// leftMinSum and rightMaxSum each use O(N) space 
// 2 priority queues each store at most n + 1 elements = O(n)
