class Solution {
public:
    int buyChoco(vector<int>& prices, int money) {
        int smallest = INT_MAX;
        int secondSmallest = INT_MAX;
        
        for(int num : prices) {
            if(num < smallest) {
                secondSmallest = smallest;
                smallest = num;
            } else {
                secondSmallest = min(secondSmallest, num);
            }
        }

        int leftoverMoney = money - (smallest + secondSmallest);

        return leftoverMoney < 0 ? money : leftoverMoney;
    }
};

// TC: O(n)
// SC: O(1)