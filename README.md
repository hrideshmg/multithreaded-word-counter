# Multi-threaded Word Counter

This project is a C++ application that counts the frequency of words in a text file. It leverages multi-threading to process large files quickly by dividing the text into chunks and processing them in parallel.

## Requirements

- A C++ compiler with C++11 support (or newer), such as g++ or clang++.

## Installation

1.  Clone the repository or download the source code.
2.  Compile the `main.cpp` file using a C++ compiler.

    ```bash
    g++ main.cpp -o word_counter
    ```

## Usage

1.  Create a file named `input.txt` in the same directory as the executable.
2.  Add some text content to `input.txt`.
3.  Run the compiled program from your terminal:

    ```bash
    ./word_counter
    ```

The program will read the content of `input.txt`, count the words, and print the results to the console, sorted by frequency in descending order.

## Features

-   **Multi-threaded Processing**: Utilizes multiple threads to speed up the word counting process on large files.
-   **Word Frequency Analysis**: Counts the occurrences of each word in a given text.
-   **Case-Insensitive Counting**: Converts all words to lowercase to ensure that words like "The" and "the" are counted as the same.
-   **Punctuation Removal**: Strips punctuation from words before counting.
-   **Sorted Output**: Displays the word counts sorted from most frequent to least frequent.
