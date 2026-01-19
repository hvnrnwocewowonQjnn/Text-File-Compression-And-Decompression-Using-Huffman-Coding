/**
 * Huffman Coding for Text File Compression and Decompression
 * Reference: https://www.geeksforgeeks.org/dsa/text-file-compression-and-decompression-using-huffman-coding/
 * * This program implements:
 * 1. Frequency calculation
 * 2. Min-Heap based Huffman Tree construction
 * 3. Bit-level compression
 * 4. Header storage (Unique count, Total count, Code mapping)
 * 5. Decompression using the stored header and bitstream
 */

#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <map>
#include <string>
#include <cmath>
#include <bitset>

using namespace std;

// --- Data Structures ---

struct Node {
    char ch;
    int freq;
    Node *left, *right;

    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
};

// Comparison logic for the Min-Heap (Priority Queue)
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq; // Min-heap based on frequency
    }
};

// --- Helper Functions ---

// Convert a binary string (e.g., "010") to a decimal integer
int binaryToDecimal(string binaryString) {
    int val = 0;
    int p = 0;
    for (int i = binaryString.length() - 1; i >= 0; i--) {
        if (binaryString[i] == '1') {
            val += pow(2, p);
        }
        p++;
    }
    return val;
}

// Convert a decimal integer back to a binary string of specific length
string decimalToBinary(int decimal, int length) {
    string binary = "";
    for (int i = 0; i < length; i++) {
        binary = ((decimal % 2 == 0) ? "0" : "1") + binary;
        decimal /= 2;
    }
    return binary;
}

// Recursive function to generate Huffman codes from the tree
void generateCodes(Node* root, string str, map<char, string>& huffmanCode, map<char, pair<int, int>>& fileHeaderMap) {
    if (!root) return;

    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
        // Store length and decimal representation for the file header
        fileHeaderMap[root->ch] = { (int)str.length(), binaryToDecimal(str) };
    }

    generateCodes(root->left, str + "0", huffmanCode, fileHeaderMap);
    generateCodes(root->right, str + "1", huffmanCode, fileHeaderMap);
}

// Rebuild the Huffman Tree from the header information during decompression
void insertCodeIntoTree(Node* root, char ch, int len, int dec) {
    string code = decimalToBinary(dec, len);
    Node* curr = root;
    for (char bit : code) {
        if (bit == '0') {
            if (!curr->left) curr->left = new Node('\0', 0);
            curr = curr->left;
        } else {
            if (!curr->right) curr->right = new Node('\0', 0);
            curr = curr->right;
        }
    }
    curr->ch = ch; // Set character at the leaf
}

// --- Main Operations ---

void compressFile(const string& inputFile, const string& outputFile) {
    ifstream in(inputFile, ios::binary);
    if (!in) {
        cerr << "Error: Could not open input file: " << inputFile << endl;
        return;
    }

    // 1. Calculate Frequency
    map<char, int> freqMap;
    char ch;
    int totalCharCount = 0;
    while (in.get(ch)) {
        freqMap[ch]++;
        totalCharCount++;
    }
    in.clear(); // Reset file flags
    in.seekg(0); // Rewind

    if (totalCharCount == 0) {
        cerr << "File is empty." << endl;
        return;
    }

    // 2. Build Huffman Tree
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto const& [key, val] : freqMap) {
        pq.push(new Node(key, val));
    }

    while (pq.size() > 1) {
        Node* left = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* sum = new Node('\0', left->freq + right->freq);
        sum->left = left;
        sum->right = right;
        pq.push(sum);
    }
    Node* root = pq.top();

    // 3. Generate Codes
    map<char, string> huffmanCode;
    map<char, pair<int, int>> fileHeaderMap; // Stores {len, dec}
    generateCodes(root, "", huffmanCode, fileHeaderMap);

    // 4. Write Compressed File
    ofstream out(outputFile, ios::binary);
    
    // Header Part A: Number of unique characters
    int uniqueCount = fileHeaderMap.size();
    out.write(reinterpret_cast<const char*>(&uniqueCount), sizeof(uniqueCount));
    
    // Header Part B: Total number of characters (for stopping decompression)
    out.write(reinterpret_cast<const char*>(&totalCharCount), sizeof(totalCharCount));

    // Header Part C: The Mapping (Char, Length, DecimalCode)
    for (auto const& [key, val] : fileHeaderMap) {
        out.write(&key, sizeof(char));
        int len = val.first;
        int dec = val.second;
        out.write(reinterpret_cast<const char*>(&len), sizeof(len));
        out.write(reinterpret_cast<const char*>(&dec), sizeof(dec));
    }

    // Body: Compressed Data
    char currentByte = 0;
    int bitCount = 0;
    
    while (in.get(ch)) {
        string code = huffmanCode[ch];
        for (char bit : code) {
            if (bit == '1') {
                currentByte = currentByte | (1 << (7 - bitCount));
            }
            bitCount++;
            if (bitCount == 8) {
                out.write(&currentByte, sizeof(char));
                currentByte = 0;
                bitCount = 0;
            }
        }
    }
    // Write remaining bits if needed
    if (bitCount > 0) {
        out.write(&currentByte, sizeof(char));
    }

    in.close();
    out.close();
    cout << "Compressed successfully to " << outputFile << endl;
}

void decompressFile(const string& inputFile, const string& outputFile) {
    ifstream in(inputFile, ios::binary);
    if (!in) {
        cerr << "Error: Could not open compressed file." << endl;
        return;
    }

    // 1. Read Header
    int uniqueCount, totalCharCount;
    in.read(reinterpret_cast<char*>(&uniqueCount), sizeof(uniqueCount));
    in.read(reinterpret_cast<char*>(&totalCharCount), sizeof(totalCharCount));

    // 2. Rebuild Huffman Tree
    Node* root = new Node('\0', 0);
    for (int i = 0; i < uniqueCount; i++) {
        char ch;
        int len, dec;
        in.read(&ch, sizeof(char));
        in.read(reinterpret_cast<char*>(&len), sizeof(len));
        in.read(reinterpret_cast<char*>(&dec), sizeof(dec));
        insertCodeIntoTree(root, ch, len, dec);
    }

    // 3. Decode Data
    ofstream out(outputFile, ios::binary);
    Node* curr = root;
    char byte;
    int charsDecoded = 0;

    while (in.read(&byte, sizeof(char)) && charsDecoded < totalCharCount) {
        // Process each bit of the byte
        for (int i = 7; i >= 0; i--) {
            int bit = (byte >> i) & 1;
            
            if (bit == 0) curr = curr->left;
            else curr = curr->right;

            // Found a leaf
            if (!curr->left && !curr->right) {
                out.put(curr->ch);
                charsDecoded++;
                curr = root; // Reset to root
                
                // Stop exactly when we have restored all characters
                // (This ignores padding bits at end of file)
                if (charsDecoded == totalCharCount) break;
            }
        }
    }

    in.close();
    out.close();
    cout << "Decompressed successfully to " << outputFile << endl;
}

int main() {
    int choice;
    string inputFileName, outputFileName;

    cout << "=== Huffman File Compression ===\n";
    cout << "1. Compress File\n";
    cout << "2. Decompress File\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {
        cout << "Enter input file name (e.g., text.txt): ";
        cin >> inputFileName;
        cout << "Enter output file name (e.g., compressed.bin): ";
        cin >> outputFileName;
        compressFile(inputFileName, outputFileName);
    } else if (choice == 2) {
        cout << "Enter compressed file name (e.g., compressed.bin): ";
        cin >> inputFileName;
        cout << "Enter output file name (e.g., decompressed.txt): ";
        cin >> outputFileName;
        decompressFile(inputFileName, outputFileName);
    } else {
        cout << "Invalid choice.\n";
    }

    return 0;
}
