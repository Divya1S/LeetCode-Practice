Problem Statement: 
Given an integer array nums of size N. return the maximum result of nums[i] ^ nums[j] (bitwise XOR) where
0 <= i <= j < N. 

Constraints: 
1 <= N <= 2 * 10^5
0 <= nums[i] <= 2^31 - 1

Examples
Example 1
Input: nums = [3, 10, 5, 25, 2, 8]
Output: 28
Explanation: The maximum XOR comes from 5 ^ 25:
5 = {00101}_2 
25 = {11001}_2 

Method and Technique Used: Greedy MSB-to-LSB Traversal on Binary Trie 

// Checking every pair with nested loops takes O(N^2) time,
// which times out when N = 2 * 10^5 
// A Binary Trie reduces this to near linear-time using 2 key properties of XOR: 
// 1. Bitwise Opposite Rule:
// Two bits produce 1 under XOR if and only if they differ 

// 2. Most Significant Bit(MSB) Dominance:
// For any bit position k, 2^k is strictly greater than the sum of 
// all lower bits combined. Setting a higher bit to 1 always beats 
// any combination of lower bits.

// How Binary Trie works:
// Instead of 26 pointers for letters 'a' - 'z' each node stores only links[2] for bits 0 and 1 
// No isEnd flag is needed becoz every number is inserted with exact same fixed bit length 

// Bit range choice:
// since nums[i] ranges from [0, 2^31-1] every value fits in 31 bits (indices 30 down to 0)

// Step 1: 
// Insert all numbers:
// Insert each number's binary representation from MSB(bit 30) down to LSB (bit 0)

// Step 2: 
// Greedy Query: 
// For each number walk the Trie from bit 30 down to 0
// At each bit position i:
// Let bit = (num >> i) & 1 
// If the opposite bit (1 - bit) exitst in the Trie, move there and set bit i of the result (maxNum |= (1 << 1))
// Otherwise follow bit (leaving bit i of the result as 0)
// bcoz num itself is already in the Trie, at least one of the two branches is guaranteed to exist at every level 

struct Node {
    Node* links[2] = {nullptr, nullptr};

    bool containsKey(int bit) {
        return links[bit] != nullptr;
    }

    Node* get(int bit) {
        return links[bit];
    }

    void put(int bit, Node* node) {
        links[bit] = node;
    }
};

class Trie {
private:
    Node* root;
    static constexpr int MAX_BIT = 30;

public: 
    Trie() {
        root = new Node();
    }

    //insert the binary representation of 'num' from MSB (bit 30) tp LSB (bit 0)
    void insert(int num) {
        Node* node = root;
        for (int i = MAX_BIT; i>=0; i--) {
            int bit = (num >> i) & 1;
            if (!node->containsKey(bit)) {
                node->put(bit, new Node());
            }
            node = node->get(bit);
        }
    }

    //greedly maximize XOR against all numbers currently stored in Trie 
    int getMax(int num) {
        Node* node = root;
        int maxNum = 0;

        for (int i = MAX_BIT; i>= 0; i--) {
            int bit = (num >> i) & 1;
            int opposite = 1 - bit;

            //prefer the opposite bit so the i-th of (num ^ other) becomes 1
            if(node->containsKey(opposite)) {
                maxNum |= (1 << i);
                node = node->get(opposite);
            } else {
                //opposite bit unavailable, follow matching bit (XOR bit stays 0)
                node = node->get(bit);
            }
        }

        return maxNum;
    }
};

int findMaximumXOR(const vector<int>& nums) {
    Trie trie;

    //step 1: insert every number into the Binary Trie 
    for (int num : nums) {
        trie.insert(num);
    }

    //step2: query each number to find the globally maximum XOR pair 
    int maxXor = 0;
    for (int num : nums) {
        maxXor = max(maxXor, trie.getMax(num));
    }
    return maxXor;
}

int main() {
    vector<int> nums1 = {3, 10, 5, 25, 2, 8};
    cout << findMaximumXOR(nums1) << endl; // Output: 28

    vector<int> nums2 = {14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70};
    cout << findMaximumXOR(nums2) << endl; // Output: 127

    vector<int> nums3 = {0};
    cout << findMaximumXOR(nums3) << endl; // Output: 0

    return 0;
}

// N = num of elements in nums 
// B = bit width (B = 31)

// TC: 
// Inserting all numbers : O(N * B)
// Querying all numbers: O(N * B)
// Total Time: O(N) since B = 31 (fixed constant)

// SC: O(N * B)
