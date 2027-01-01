//Greedy 
//Any hamster 'H' must get food from either i - 1 or i + 1
//Choosing i + 1 whenever possible never hurts future choices 
//it either feeds 1 hamster(same as i - 1) or 2 hamsters and never blocks a later hamster from using it own right side 
class Solution {
public:
    int minimumBuckets(string hamsters) {
        int n = hamsters.length();
        int foodCount = 0;
        for (int i = 0; i < n; i++) {
            if(hamsters[i] == 'H') {
                if (i + 1 < n && hamsters[i+1] == '.') {
                    foodCount++;
                    i += 2;
                }
                else if (i > 0 && hamsters[i-1] == '.') {
                    foodCount++;
                }
                else {
                    return -1;
                }
            }
        }

        return foodCount;
    }
};

// TC: O(n)
// single pass 

// SC: O(1)