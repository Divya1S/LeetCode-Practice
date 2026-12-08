// 1.Brute Force:
// First count the frequencies of each chracter first, and then directly sort the original string based on those frquencies. If 2 characters have the same frequency we sort them by their value to ensure identical chracters group together.

// class Solution {
// public:
//     string frequencySort(string s) {
//         //Count the frequency of each character 
//         int freq[128] = {0};
//         for (char c : s) {
//             freq[c]++;
//         }

//         //Sort the string using a custom lambda function 
//         sort(s.begin(), s.end(), [&](char a, char b) {
//             //If frquencies are the same group identical chracters together 
//             if (freq[a] == freq[b]) {
//                 return a > b;
//             }

//             //Otherwise sort by descending frequency 
//             return freq[a] > freq[b];
//         });

//         return s;
//     }
// };

// TC: O(nlogn) sorting takes nlogn time.
// SC: O(1) auxiliary space.
// The freq array is of fixed size (128 for ASCII characters) which takes constant extra space 

// 2.Better Approach (Max-Heap/Priority queue)
// Instead of sorting the entire string (which contains duplicate chracters) we can just sort the unique chracters. We can push the unique chracters and their frequencies into Max-Heap(Priority Queue). The heap will automatically keep the characters and their frequencies into a Max-heap. The heap will automatically keep the character with the highest frequency at the top.

// class Solution {
// public:
//     string frequencySort(string s) {
//         //Count character frequencies 
//         unordered_map<char, int> freq;
//         for (char c : s) {
//             freq[c]++;
//         }

//         //Push to a max heap. Pairs are sorted by the first element (frequency) by default
//         priority_queue<pair<int, char>> pq;
//         for (auto& it : freq) {
//             pq.push({it.second, it.first});
//         }

//         //Rebuild the string
//         string result = "";
//         while (!pq.empty()) {
//             int count = pq.top().first;
//             char c = pq.top().second;
//             pq.pop();

//             //Append the chracter 'count' times 
//             result.append(count, c);
//         }

//         return result;
//     }
// };

// TC: O(n + klogk)
// building a freq map takes O(n) 
// inserting the unique chracters into the priority queue takes O(klogk) k: is no. of unique chracters 
// rebuilding the string takes O(n)
// klogk is effectively constant 

// SC: O(k) for storing the frequencies in the hash map and the heap.

// 3.Optimal Approach (Bucket Sort)
// Becoz the maximum frequency a character can have is the length of the string itself(if the string is entirely one chracter like "aaaa") we can use bucket sort 
// We create an array of buckets where the index of the bucket represents the frequency. We place each character into the bucket corresponding to its count, and then iterate through the buckets backwards to build the final string.

// class Solution {
// public:
//     string frequencySort(string s) {
//         //Count character frequencies 
//         int freq[128] = {0};
//         int maxFreq = 0;
//         for (char c : s) {
//             freq[c]++;
//             maxFreq = max(maxFreq, freq[c]);
//         }

//         //Create buckets. The index represents the frequency 
//         //Size is maxFreq + 1 coz freq goes from 1 to maxFreq
//         vector<vector<char>> buckets(maxFreq + 1);
//         for(int i = 0; i < 128; i++) {
//             if (freq[i] > 0) {
//                 buckets[freq[i]].push_back((char)i);
//             }
//         }

//         //Rebuild the string by reading buckets from highest freq to lowest 
//         string result = "";
//         for (int i = maxFreq; i > 0; i--) {
//             for (char c : buckets[i]) {
//                 result.append(i, c);
//             }
//         }

//         return result;
//     }
// };

// TC: O(n) 
// we do a single pass to count freq a pass over the 128 const ASCII characters to populate buckets, and final pass proportional to n to construct the string. There is no sorting overhead.

// SC: O(n) 
// in worst case the buckets vector requires space proportional to the max freq which can be up to N.