//Backtracking

// Whenever it finds the first letter of the word it kicks off DFS in all 4 directions(up, down, left, right) to try and build the rest of the word.

class Solution {
public:
    int m, n;
    vector<vector<int>> directions{{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    bool find(vector<vector<char> >& board, int i, int j, int idx, string& word) {
        if (idx == word.length()) {
            return true;
        }

        if (i < 0 || j < 0 || i >= m || j >= n || board[i][j] == '$') {
            return false;
        }

        if(board[i][j] != word[idx]) {
            return false;
        }

        char temp = board[i][j];
        board[i][j] = '$';

        for (auto &dir : directions) {
            int new_i = i + dir[0];
            int new_j = j + dir[1];

            if(find(board, new_i, new_j, idx+1, word)) {
                return true;
            }
        }

        board[i][j] = temp;

        return false;
    }

    bool exist(vector<vector<char> >& board, string word) {
        m = board.size();
        n = board[0].size();

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == word[0] && find(board, i, j, 0, word)) {
                    return true;
                }
            }
        }

        return false;
    }
};

// m = no of rows 
// n = no of columns 
// L = length of word 

// TC: O(m * n * 3^L)
// grid traversal: the nested loops in 'exist' check every cell as a potential starting point which is m * n cells 
// backtracking: from a starting cell 'find' explores up to L levels deep
// At first character we can branch in 4 directions 
// At every subsequent char we cannot go back to the cell we just came from so it is marked as '$', leaving atmost 3 valid directions
// This gives atmost 4 * 3^L-1 paths per starting cell

// SC: O(L)
// recursion stack: 'find' function recurses atmost L levels deep
// marking visited cells directly on board avoids allocating extra O(m * n) space 