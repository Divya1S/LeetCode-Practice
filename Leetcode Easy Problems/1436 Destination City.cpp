//Using hashmap
// class Solution {
// public:
//     string destCity(vector<vector<string>>& paths) {
//         unordered_map<string, int> mp;

//         for (auto& path : paths) {
//             string source = path[0];
//             mp[source] = 1;
//         }

//         for (auto& path : paths) {
//             string destination = path[1];
//             if(mp[destination] != 1) {
//                 return destination;
//             }
//         }

//         return "";
//     }
// };

// N = num of paths(paths.size()) 
// L = max length of a city name string 

// TC: O(N) or O(N * L) avg worst case O(N^2) or O(N^2 * L)
// SC: O(N) or O(N*L)

//Using set 
class Solution {
public:
    string destCity(vector<vector<string>>& paths) {
        unordered_set<string> st;

        for (auto& path : paths) {
            string source = path[0];
            st.insert(source); //outgoing edge
        }

        for (auto& path : paths) {
            string destination = path[1];

            if(st.find(destination) == st.end()) {
                return destination;
            }
        }

        return "";
    }
};

// TC: O(N) or O(N * L) avg worst case O(N^2) or O(N^2 * L)
// SC: O(N) or O(N*L)