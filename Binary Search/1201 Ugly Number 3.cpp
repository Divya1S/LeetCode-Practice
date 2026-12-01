//Binary Search on Answers
class Solution {
public:
    typedef long long ll;

    ll ab, bc, ac, abc;

    //counts how many positive integers <= n are divisible by a, b and c
    //Uses Inclusion Exclusion Principle
    ll countUglyNumbers(ll n, ll a, ll b, ll c) {
        ll count = n/a + n/b + n/c;

        count -= n/ab;
        count -= n/bc;
        count -= n/ac;

        count += n/abc;

        return count;
    }
    
    //using binary search on answer space 
    int nthUglyNumber(int n, int a, int b, int c) {
        ab = lcm(1LL * a, 1LL * b);
        bc = lcm(1LL * b, 1LL * c);
        ac = lcm(1LL * a, 1LL * c);
        abc = lcm(1LL * ab, 1LL * c);

        //search range: [1, 2 * 10^9] 
        ll lptr = 1;
        ll rptr = 2e9;
        ll result = 2e9;

        //binary search for the smallest number 'mid' that has at least 'n' ugly numbers <= mid
        while (lptr <= rptr) {
            ll mid = lptr + (rptr - lptr) / 2;

            if(countUglyNumbers(mid, a, b, c) >= n) {
                result = mid; //Valid candidate: try to find a smaller one
                rptr = mid - 1;
            }else {
                lptr = mid + 1; //Too few ugly numbers: search the upper half
            }
        }

        return result;
    }
};

// TC: O(log(max(a,b,c)) + logR)
// R = 2 * 10^9 is the search space upper bound
// LCM Precomputation: lcm relies on the Euclidean algo for GCD taking O(log(max(a,b,c))) time across the four calls 
// binary search: halves the search space [1, 2 * 10^9] each iteration running at most log(2 * 10^9) ~ 31 times 
// R is fixed 2 * 10^9 this is effectively O(1) in practice

// SC: O(1)