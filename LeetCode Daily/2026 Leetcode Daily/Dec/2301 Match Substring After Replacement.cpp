//Brute Force Sliding Window(Naive Substring Matching) combined with a (hash table)map lookup
class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int m = s.length();
        int n = sub.length();

        //build a look up table: mp[original_char_from_sub] = {set of allowed new_chars}
        unordered_map<char, unordered_set<char>> mp;
        for (auto &mapping : mappings) {
            char from = mapping[0];
            char to = mapping[1];

            mp[from].insert(to);
        }

        //sliding window of length n across every valid starting index in s 
        for (int i = 0; i <= m - n; i++) { //m-n bcoz we need window of len n that fits completely inside s
            bool found = true; //for every new window we initially assume that the entire window can match sub

            //Note:
            //i tells us where the current window starts 
            //j tells us which char inside that window we are checking

            //check if sub can match the substring s
            for (int j = 0; j < n; j++) {
                char c1 = sub[j]; //character in sub
                char c2 = s[i + j]; //corresponding character in s
                //why i + j bcoz i is starting position of the window and j is the position inside that window

                //mismatch if characters differ AND no valid one-way replacement exists
                if(c1 != c2 && !mp[c1].count(c2)) {
                    found = false;
                    break; //early exit no need to check the rest of this window
                }
            }

            //All n characters matched
            if(found) {
                return true;
            }
        }

        return false;
    }
};

// m = len of s 
// n = len of sub
// K = num of rules in mappings

// TC: O(K + (m - n + 1) * n) which simplifies to O(K + m * n) in worst case 
// building hash map takes O(K) time 
// outer loop runs m - n + 1 times and inner loop runs up to n times with O(1) avg hash lookups O(m * n)

// SC: O(1) aux space 
// s, sub mapping only contain alphanumeric characters 

//Note:
// !mp[c1].count(c2);
// how are map looks
// mp['b'] = {'3', '4'};
// mp['b'].count('3')
// count() func checks whether c2 exists inside the set
// since '3' exits in the set it returns 1
// mp['b'].count('5')
// since '5' does not exist in the set we return 0
// count()
// 1 : char exits 
// 0: char does not exit

// NOT operatior (!)
// !1 : false 
// !0 : true

// !mp['b'].count('3')
// !1
// false 

// If the two characters are different AND there is no allowed replacement for them, then this window cannot match.