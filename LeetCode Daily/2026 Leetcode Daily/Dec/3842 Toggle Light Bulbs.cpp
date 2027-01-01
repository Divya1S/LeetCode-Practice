class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        bool isOn[101] = {false};

        for(int b : bulbs) {
            isOn[b] = !isOn[b];
        }

        vector<int> result;

        for(int i = 1; i <= 100; i++) {
            if (isOn[i]) {
                result.push_back(i);
            }
        }
        return result;
    }
};

// TC: O(M+N)
// SC: O(M)

// Core Intuition
// Because the bulb numbers are strictly bounded between 1 and 100, you don't need a hash map or a sorting step:

// Track the on/off state of each bulb using a fixed-size boolean array of length 101 (initially all false).

// Flip the boolean value for each bulb listed in bulbs.

// Scan the array from index 1 to 100 and collect every index that is true. Scanning in order automatically produces the result sorted in ascending order.