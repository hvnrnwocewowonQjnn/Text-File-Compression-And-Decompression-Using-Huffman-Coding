# Huffman Coding File Compression Tool

A C++ implementation of the Huffman Coding algorithm for lossless text file compression and decompression. This tool reduces file size by encoding frequent characters with shorter binary codes and infrequent characters with longer codes.

## Features

* **Lossless Compression:** Reduces file size without losing any data.
* **Custom Binary File Format:** Stores metadata (frequency headers) and compressed bitstreams efficiently.
* **Menu-Driven Interface:** Simple command-line interface to choose between compression and decompression.
* **Bitwise Operations:** Handles data at the bit level for efficient storage.

## Prerequisites

* A C++ Compiler (GCC, Clang, MSVC) that supports C++11 or higher.

## How to Compile and Run

1.  **Save the code:**
    Save the C++ source code into a file named `huffman.cpp`.

2.  **Compile:**
    Open your terminal or command prompt and run:
    ```bash
    g++ huffman.cpp -o huffman
    ```

3.  **Run:**
    Execute the generated binary:
    * **Linux/Mac:** `./huffman`
    * **Windows:** `huffman.exe`

## Usage Guide

### 1. Compressing a File
1.  Create a text file (e.g., `input.txt`) with some content.
2.  Run the program and select **Option 1**.
3.  Enter the input filename (`input.txt`).
4.  Enter the desired output filename (e.g., `compressed.bin`).
5.  The program will generate the compressed binary file.

### 2. Decompressing a File
1.  Run the program and select **Option 2**.
2.  Enter the name of the compressed file (e.g., `compressed.bin`).
3.  Enter the desired output filename for the restored text (e.g., `output.txt`).
4.  The program will reconstruct the original file.

## Technical Details

### Compressed File Structure
The compressed binary file follows a specific format to allow reconstruction of the Huffman Tree during decompression:

| Section | Size | Description |
| :--- | :--- | :--- |
| **Unique Count** | 4 bytes (`int`) | Number of unique characters in the original file. |
| **Total Count** | 4 bytes (`int`) | Total number of characters in the original file (used to ignore padding bits). |
| **Header Map** | Variable | A list of `{Character, Length, Code}` entries used to rebuild the Huffman Tree. |
| **Body** | Variable | The actual file content compressed into a bitstream. |

### Data Structures Used
* **Min-Heap (Priority Queue):** To build the Huffman Tree efficiently.
* **Binary Tree:** Represents the Huffman coding scheme where leaves are characters and paths are binary codes.
* **Maps (Hash Tables):** To store frequency counts and generated codes for O(1) access.

## Example

```bash
$echo "hello huffman" > file.txt$ g++ huffman.cpp -o huffman
$ ./huffman

=== Huffman File Compression ===
1. Compress File
2. Decompress File
Enter choice: 1
Enter input file name: file.txt
Enter output file name: file.bin
Compressed successfully to file.bin

$ ./huffman
=== Huffman File Compression ===
1. Compress File
2. Decompress File
Enter choice: 2
Enter compressed file name: file.bin
Enter output file name: restored.txt
Decompressed successfully to restored.txt

$ cat restored.txt
hello huffman
