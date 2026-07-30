
# Speller — Fast Hash Table Dictionary & Spell Checker

## Description
Speller is a high-performance C application designed to spell-check an input text file using a custom, in-memory dictionary. Built as part of Harvard University's CS50x curriculum, this project focuses on low-level system design, dynamic memory management, and efficient searching using a Hash Table with Separate Chaining.

The implementation in `dictionary.c` minimizes runtime execution time while guaranteeing $O(1)$ average-time lookup complexity and ensuring zero memory leaks during full text evaluation.

## Key Technical Features
* **Custom Hash Table Architecture:** Utilizes a global hash table consisting of $2^{16}$ ($65,536$) buckets.
* **DJB2 Hashing Algorithm:** Employs a modified variant of Daniel J. Bernstein's DJB2 string hashing function combined with fast bitwise mask indexing (`hash & (N - 1)`).
* **Separate Chaining Collision Resolution:** Uses singly linked lists to resolve hash collisions gracefully without primary/secondary clustering.
* **Robust Memory Safety:** Implements strict allocation validation and comprehensive deallocation routines verified against `valgrind`.

## API Function Reference (`dictionary.c`)

### 1. `bool load(const char *dictionary)`
* Opens the specified dictionary file from disk.
* Allocates dynamic heap memory for each word read using `fscanf`.
* Computes the hash bucket index and prepends nodes to the corresponding linked list.
* Tracks global loaded word counts.

### 2. `unsigned int hash(const char *word)`
* Accepts a string input and converts characters to lowercase on-the-fly (`tolower`).
* Calculates a polynomial hash value using bit-shifting (`(hash << 5) + hash`).
* Maps the hash result to table boundaries using bitwise bitmasking instead of costly division modulo operations.

### 3. `bool check(const char *word)`
* Hashes the input target word.
* Traverses the target bucket linked list using pointer operations.
* Performs case-insensitive comparisons against stored node words via `strcasecmp`.

### 4. `unsigned int size(void)`
* Returns the total count of words currently loaded in memory.

### 5. `bool unload(void)`
* Iterates through every bucket in the hash table (`0` to `N - 1`).
* Traverses linked lists, tracking node references with temporary pointers, and releases memory using `free()`.
* Ensures all allocated resources are reclaimed without leaving dangling pointers.

## Compilation and Usage

Compile the project using `make`:

```bash
make speller

Execute the spell checker on a text file using a dictionary:

./speller dictionaries/large texts/lalaland.txt

To verify that all dynamically allocated nodes in load() are correctly freed by unload(), execute:

valgrind --leak-check=full ./speller dictionaries/small texts/cat.txt

A successful execution must report:
All heap blocks were freed -- no leaks are possible.
