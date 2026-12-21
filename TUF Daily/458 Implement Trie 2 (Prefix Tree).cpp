class Trie {
private: 
    struct Node {
        Node* links[26] = {nullptr}; 
        int cntEndWith = 0;
        int cntPrefix = 0;

        bool containsKey(char ch) {
            return links[ch - 'a'] != nullptr;
        }

        Node* get(char ch) {
            return links[ch - 'a'];
        }

        void put(char ch, Node* node) {
            links[ch - 'a'] = node;
        }
    };

    Node* root;

public:
    Trie() {
        root = new Node();
    }

    void insert(string word) {
        Node* node = root;
        for (char ch : word) {
            if(!node->containsKey(ch)) {
                node->put(ch, new Node());
            }

            node = node->get(ch);
            node->cntPrefix++; 
        }
        node->cntEndWith++;
    }

    int countWordsEqualTo(string word) {
        Node* node = root;
        for(char ch : word) {
            if(!node->containsKey(ch)) {
                return 0;
            }
            node = node->get(ch);
        }
        return node->cntEndWith;
    }

    int countWordsStartingWith(string word) {
        Node* node = root;
        for (char ch : word) {
            if(!node->containsKey(ch)) {
                return 0;
            }
            node = node->get(ch);
        }
        return node->cntPrefix;
    }

    void erase(string word) {
        Node* node = root;
        for(char ch : word) {
            node = node->get(ch);
            node->cntPrefix--;
        }
        node->cntEndWith--;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * int param_2 = obj->countWordsEqualTo(word);
 * int param_3 = obj->countWordsStartingWith(prefix);
 * obj->erase(word);
 */

// L: len of word or prefix 
// M: total number of characters inserted across all insert cells 

//  TC: 458 
//  Trie(): O(1)
//  insert(word): O(L)
//  countWordsEqualTo(word): O(L)
//  countWordsStartingWith(word): O(L)
//  erase(word): O(L)

//  SC: O(M * 26)
//  O(M) in worst case when words share no common prefixs and every inserted character allocates a new node holding 26 pointers and 2 integers