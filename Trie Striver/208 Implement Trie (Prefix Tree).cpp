//Prefix Tree or (Boolean Flag Trie)
class Trie {
private:
    struct Node {
        Node* links[26] = {nullptr}; //pointers for 'a' to 'z'
        bool isEnd = false; //True if a word ends at this node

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
    //initialize the Trie with an empty root node
    Trie() {
        root = new Node();
    }
    
    //Insert a word into the Trie character by character 
    void insert(string word) {
        Node* node = root;
        for (char ch : word) {
            if(!node->containsKey(ch)) {
                node->put(ch, new Node());
            }
            node = node->get(ch);
        }

        //mark the final node as the end of a valid word 
        node->isEnd = true;
    }
    
    //return true only if the full word exists and ends at a marked node
    bool search(string word) {
        Node* node = root;
        for(char ch : word) {
            if(!node->containsKey(ch)) {
                return false;
            }
            node = node->get(ch);
        }
        return node->isEnd;
    }
    
    //return true if any inserted word follows the entire prefix path
    bool startsWith(string prefix) {
        Node* node = root; 
        for (char ch : prefix) {
            if(!node->containsKey(ch)) {
                return false;
            }
            node = node->get(ch);
        }
        return true;
    }
};

/**
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * bool param_2 = obj->search(word);
 * bool param_3 = obj->startsWith(prefix);
 */

 //links[26]: An array of 26 child pointers, one for each lowercase letter 'a' through 'z'
 //isEnd: A boolean flag marking whether a complete inserted word ends at that node 

// L = len of word or prefix 
// M = total number of characters inserted across all insert calls 

//  TC: 
//  Trie(): O(1) //Allocates a single root node 
//  insert(word): O(L) //visits or creates one node per character in word 
//  search(word): O(L) //follows at most L child pointers and checks isEnd 
//  startsWith(prefix): O(L) //follows at most L child pointers to verify the prefix path exists 

//  SC: O(M * 26) 
//  O(M) in worst case when inserted words share no common prefixes and every character allocates a new node with 26 pointers 