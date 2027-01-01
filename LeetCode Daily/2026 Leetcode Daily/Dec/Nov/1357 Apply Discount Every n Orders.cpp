/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */

class Cashier {
public:
    int n;
    int discount;
    unordered_map<int, int> mp; //prod_id, price
    int customer_number = 0;

    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        for (int i = 0; i < products.size(); i++) {
            int id = products[i];
            int price = prices[i];

            mp[id] = price; //thuis inserts the product ID and its price into the map
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customer_number++;

        double bill = 0;

        for(int i = 0; i < product.size(); i++) {
            int id = product[i];
            int count = amount[i];

            bill += mp[id] * count;
        }

        if (customer_number == n) {
            customer_number = 0;
            bill = bill * (100 - discount) / 100.0;
        }

        return bill;
    }
};

//  TC: 
//  Cashier Constructor: O(P) average
//  The loop iterates over all P products inserting each (prod_id, price) pair into unsorted_map in O(1) avg time.
//  In worst case (severe hash collisons) each insertion can degrade to O(P) giving O(P^2) overall 

//  getBill: O(K) avg 
//  The loop iterates through the K purchased items performing an O(1) avg time lookup in map for each item
//  In worst case of hash collsion each lookup takes O(P) yeilding O(K * P)

//  SC:
//  Overall class: O(P)
//  the unordered map stores P key - value pairs.
//  getBill: O(K)
