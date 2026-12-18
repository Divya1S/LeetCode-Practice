1. Important prerequisites
You should understand these five concepts:
1. Root node: The starting point of the Trie.
2. Child node: A node connected to another node.
3. Prefix: The beginning portion of a word. For example, app is a prefix of apple.
4. End of word: How we identify that a complete word has been inserted.
5. Traversal: Moving from one node to another based on characters.

Bit manipulation:
Trie problems use a special technique called a Bitwise Trie, particularly problems involving maximum XOR.

Bit manipulation concept:
AND: a & b
OR: a | b
XOR: a ^ b
Left shift: a << 1
Right shift: a >> 1
Extracting a bit: (n >> i) & 1
Binary representation: 5 = 101

To check whether the bit at position i is set (1) or not (0), use:
if ((n >> i) & 1) {
    cout << "Bit is set";
} else {
    cout << "Bit is not set";
}

How does it work?
if (n & (1 << i))
Both approaches work.

Example:
int n = 10;  // Binary: 1010
int i = 1;   // Check bit at position 1 (0-based)

if (n & (1 << i)) {
    cout << "Set";
} else {
    cout << "Not Set";
}

Remember:
- 1 means set.
- 0 means not set.
- Bit positions are counted from the right, starting at 0.
- 1 << i creates a mask with only the i-th bit set.
// ****************************************************************************************

To turn ON (set) the bit at position i, use the bitwise OR (|) operator.
Code:
n = n | (1 << i);

You can also write:
n |= (1 << i);

int n = 10;  // Binary: 1010
int i = 0;   // Turn ON bit at position 0

n |= (1 << i);

cout << n;  // 11

Dry Run:
       1010    (10)
       0001    (1 << 0)
       ----
       1011    (11)

The bit at position 0 changes from 0 to 1.

Remember these 3 bit operations:
Check if bit is set: n & (1 << i)
Turn ON a bit: n |= (1 << i)
Turn OFF a bit: n &= ~(1 << i)
Toggle a bit: n ^= (1 << i)
  
1. Understand XOR (^)
XOR compares two bits.
Rule: XOR gives 1 when both bits are different and 0 when both bits are the same.


























  
