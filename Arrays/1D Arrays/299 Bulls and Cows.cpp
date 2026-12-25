//Single Pass Freq counting (hash array)
// since the strings only contain digits 0-9 you can use fixed-array count[10] to track unmatched digits in a single pass 
// bulls: whenever secret[i] == guess[i] increment bulls
// cows: whenever they differ use count as a balance sheet increment count[s] for digits seen in secret and decrement count[g] for digits seen in guess 
// -if count[s] is already negative, guess previously had an unmathed s, so you found a cow 
// -if count[g] is already negative, secret previously had an unmatched g, so you found a cow 

class Solution {
public:
    string getHint(string secret, string guess) {
        int bulls = 0, cows = 0;
        int count[10] = {0};

        //we traverse both strings using 'for' loop
        for (int i = 0; i < secret.length(); i++) {
            //we extract the secret and convert it from a character into an integer
            //secret[i] = '1' is a character, not the integer 1
            //subtracting '0' converts it to integer 1
            int s = secret[i] - '0';
            //similarly we extract the current digit from guess and convert it into an integer 
            //g = '7' - '0' = 7
            int g = guess[i] - '0';

            //we check whether both digits are equal at the same position 
            if (s == g) {
                bulls++;
            } else {
                if(count[s] < 0) cows++;
                if (count[g] > 0) cows++;
                count[s]++; //We encountered a secret digit that has not yet been matched.
                count[g]--; //We encountered a guessed digit that has not yet been matched.
            }
        }

        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};

// n = length of secret (and guess)

// TC: O(n)
// // the algo iterates through both strings once 

// SC: O(1)
// //bcoz the count array has a constant size of 10 