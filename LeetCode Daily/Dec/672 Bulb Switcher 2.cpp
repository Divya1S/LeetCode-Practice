// Button redundancy: Pressing Button 1 (all bulbs) is identical to pressing Button 2 (even) and Button 3 (odd) together. Because of this linear dependency, there are at most 2^3 = 8 possible bulb states regardless of how large n or presses gets.
class Solution {
public:
    int flipLights(int n, int presses) {
        if (presses == 0) return 1;
        if (n == 1) return 2;
        if (n == 2) return presses == 1 ? 3 : 4;

        //for n >= 3
        if (presses == 1) return 4;
        if (presses == 2) return 7;
        return 8;
    }
};

// TC: O(1)
// SC: O(1)