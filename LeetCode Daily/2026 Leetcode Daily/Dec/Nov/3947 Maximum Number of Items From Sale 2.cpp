class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();

        //count of each factor in items 
        vector<int> freq(n + 1, 0);
        int cheapest_price = INT_MAX;
        for (auto& vec : items) {
            int f = vec[0]; //f = factor
            int p = vec[1]; //p = price
            freq[f]++;
            cheapest_price = min(cheapest_price, p);
        }

        //factorSum[f] = how many items have a factor that is a multiple of f (including f itself)
        vector<int> factorSum(n + 1, 0); //f -> 2f, 3f....
        for (int f = 1; f <= n; f++) {
            for (int k = f; k <= n; k += f) {
                factorSum[f] += freq[k];
            }
        }

        //Store items which can give "2 copy" but ensure that its price < 2 * cheapest price 
        vector<pair<int, int>> units; //factorCount, price
        for (auto& vec : items) {
            int f = vec[0];
            int p = vec[1];

            int cnt = factorSum[f] - 1; //exculde the item itself

            if (cnt > 0 && p < 2LL * cheapest_price) {
                units.push_back({p, cnt}); //price, factorCount
            }
        }

        sort(units.begin(), units.end()); //we use price to sort as we want to use cheapest special items first, this helps maximize no of copies we can purchase

        int result = 0;

        //greedlily purchase special items
        for (auto& [price, factorCount] : units) {
            //factorCount: the max no of special items available for this price 
            //budget/price: the max num we can afford
            int k = min(factorCount, budget / price);
            budget -= k * price;
            result += 2 * k; //each special item creates "2 copy" for us
        }

        result += budget / cheapest_price; //we have already used our budget to purchase all the beneficial special items, now use whatever money is left to buy individual items at cheapest available price
        return result;
    }
};

// TC: O(nlogn) dominant operations are factorSum and sorting units 
// freq vector takes O(n) time 
// factorSum vector takes O(nlogn) time 
// units vector takes O(n) time 
// sorting: O(nlogn)
// greedy purchase O(n)


// SC: O(n)
// freq vector O(n)
// factorSum vector O(n)
// units vector O(n)