//
// Created by Alexey Yevtushenko on 2026-01-02.
//

/*
 * Huffman Coding Algorithm
 *
 * Text: "Три сороки тараторки тароторили три роки"
 *
 * Algorithm:
 * 1. Count character frequencies
 * 2. Build a priority queue (min-heap) of nodes
 * 3. Build Huffman tree by combining nodes with lowest frequencies
 * 4. Generate codes by traversing the tree
 * 5. Encode and decode the text
 */

#include <iostream>
#include <queue>
#include <map>
#include <string>
#include <vector>

using namespace std;

// Node structure for Huffman tree
struct Node {
    string ch;         // character (empty for internal nodes)
    int freq;          // frequency
    Node* left;
    Node* right;

    Node(string c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

// Comparator for priority queue (min-heap by frequency)
struct Compare {
    bool operator()(Node* a, Node* b) {
        return a->freq > b->freq;
    }
};

// Split UTF-8 string into characters
vector<string> splitUTF8(const string& text) {
    vector<string> chars;
    for (size_t i = 0; i < text.size(); ) {
        int len = 1;
        if ((text[i] & 0x80) == 0) len = 1;
        else if ((text[i] & 0xE0) == 0xC0) len = 2;
        else if ((text[i] & 0xF0) == 0xE0) len = 3;
        else if ((text[i] & 0xF8) == 0xF0) len = 4;
        chars.push_back(text.substr(i, len));
        i += len;
    }
    return chars;
}

// Count character frequencies
map<string, int> countFrequencies(const vector<string>& chars) {
    map<string, int> freq;
    for (const string& c : chars) {
        freq[c]++;
    }
    return freq;
}

// Build Huffman tree
Node* buildHuffmanTree(map<string, int>& freq) {
    priority_queue<Node*, vector<Node*>, Compare> pq;

    // Create leaf nodes for each character
    for (auto& p : freq) {
        pq.push(new Node(p.first, p.second));
    }

    // Combine nodes until one remains (the root)
    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();

        // Create internal node with combined frequency
        Node* parent = new Node("", left->freq + right->freq);
        parent->left = left;
        parent->right = right;
        pq.push(parent);
    }

    return pq.top();
}

// Generate Huffman codes by traversing the tree
void generateCodes(Node* root, string code, map<string, string>& codes) {
    if (!root) return;

    // Leaf node - store the code
    if (!root->left && !root->right) {
        codes[root->ch] = code.empty() ? "0" : code;
    }

    // Traverse left (add '0') and right (add '1')
    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

// Encode text using Huffman codes
string encode(const vector<string>& chars, map<string, string>& codes) {
    string encoded = "";
    for (const string& c : chars) {
        encoded += codes[c];
    }
    return encoded;
}

// Decode binary string using Huffman tree
string decode(const string& encoded, Node* root) {
    string decoded = "";
    Node* current = root;

    for (char bit : encoded) {
        current = (bit == '0') ? current->left : current->right;

        // Reached leaf node - output character
        if (!current->left && !current->right) {
            decoded += current->ch;
            current = root;
        }
    }
    return decoded;
}

static void run_huffman_algorithm() {
    string text = "Три сороки тараторки тароторили три роки";

    cout << "========================================" << endl;
    cout << "HUFFMAN CODING ALGORITHM" << endl;
    cout << "========================================\n" << endl;

    // Step 1: Count frequencies
    cout << "Input text: " << text << endl;

    vector<string> chars = splitUTF8(text);
    cout << "Length: " << chars.size() << " characters\n" << endl;

    map<string, int> freq = countFrequencies(chars);

    cout << "Character frequencies:" << endl;
    for (auto& p : freq) {
        if (p.first == " ")
            cout << "  ' ' : " << p.second << endl;
        else
            cout << "  '" << p.first << "' : " << p.second << endl;
    }

    // Step 2-3: Build Huffman tree
    Node* root = buildHuffmanTree(freq);

    // Step 4: Generate codes
    map<string, string> codes;
    generateCodes(root, "", codes);

    cout << "\nHuffman codes:" << endl;
    for (auto& p : codes) {
        if (p.first == " ")
            cout << "  ' ' : " << p.second << endl;
        else
            cout << "  '" << p.first << "' : " << p.second << endl;
    }

    // Step 5: Encode
    string encoded = encode(chars, codes);
    cout << "\nEncoded (binary):" << endl;
    cout << encoded << endl;
    cout << "\nEncoded length: " << encoded.length() << " bits" << endl;
    cout << "Original size: " << text.length() * 8 << " bits (UTF-8)" << endl;
    cout << "Compression: " << (1.0 - (double)encoded.length() / (text.length() * 8)) * 100 << "%" << endl;

    // Step 6: Decode
    string decoded = decode(encoded, root);
    cout << "\nDecoded text: " << decoded << endl;
    cout << "\nVerification: " << (decoded == text ? "SUCCESS" : "FAILED") << endl;
}
