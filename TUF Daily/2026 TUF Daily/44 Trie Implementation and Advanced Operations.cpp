//Counter Augmented Trie (Prefix Tree) Trie Advanced operations

struct Node {
    // Array of pointers for the 26 lowercase English letters ('a' to 'z')
    Node* links[26] = {nullptr};
    int cntEndWith = 0;  // Number of words ending at this exact node
    int cntPrefix = 0;   // Number of words sharing the prefix up to this node

    // Check if a child node exists for the given character
    bool containsKey(char ch) {
        return links[ch - 'a'] != nullptr;
    }

    // Retrieve the child node corresponding to the given character
    Node* get(char ch) {
        return links[ch - 'a'];
    }

    // Link a new child node for the given character
    void put(char ch, Node* node) {
        links[ch - 'a'] = node;
    }

    // Counter helper methods
    void increaseEnd() { cntEndWith++; }
    void increasePrefix() { cntPrefix++; }
    void deleteEnd() { cntEndWith--; }
    void reducePrefix() { cntPrefix--; }

    int getEnd() { return cntEndWith; }
    int getPrefix() { return cntPrefix; }
};

class Trie {
private:
    Node* root;

public:
    // Initialize the Trie with an empty root node
    Trie() {
        root = new Node();
    }

    // Insert a word into the Trie
    void insert(string word) {
        Node* node = root;
        for (char ch : word) {
            // Create a new node if the character path doesn't exist yet
            if (!node->containsKey(ch)) {
                node->put(ch, new Node());
            }
            node = node->get(ch);
            // Every node along the path now has one more word sharing its prefix
            node->increasePrefix();
        }
        // Mark one more complete word ending at the final character's node
        node->increaseEnd();
    }

    // Count exact occurrences of a word in the Trie
    int countWordsEqualTo(string word) {
        Node* node = root;
        for (char ch : word) {
            if (node->containsKey(ch)) {
                node = node->get(ch);
            } else {
                // Path broke early, so the word is not present
                return 0;
            }
        }
        return node->getEnd();
    }

    // Count how many words in the Trie start with the given prefix
    int countWordsStartingWith(string prefix) {
        Node* node = root;
        for (char ch : prefix) {
            if (node->containsKey(ch)) {
                node = node->get(ch);
            } else {
                // No words follow this prefix
                return 0;
            }
        }
        return node->getPrefix();
    }

    // Erase a single occurrence of a word from the Trie
    void erase(string word) {
        // Safety check: only decrement counters if the word actually exists
        if (countWordsEqualTo(word) == 0) {
            return;
        }

        Node* node = root;
        for (char ch : word) {
            node = node->get(ch);
            node->reducePrefix();
        }
        node->deleteEnd();
    }
};

/*
 * Your Trie object will be instantiated and called as such:
 * Trie* obj = new Trie();
 * obj->insert(word);
 * int param_2 = obj->countWordsEqualTo(word);
 * int param_3 = obj->countWordsStartingWith(prefix);
 * obj->erase(word);
 */

// Trie(): O(1)
// insert(word): O(L)
// countWordsEqualTo(word): O(L)
// countWordsStartingWith(prefix)
// erase(word): O(L)

// SC: O(N * L * 26)
