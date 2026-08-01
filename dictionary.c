// Implements a dictionary's functionality using custom hash logic

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Number of buckets in hash table (2^15 buckets)
const unsigned int N = (1 << 15);

// Hash table array
node *table[N];

//Global counter for total loaded words (using unsigned int to match size() return type)
unsigned int n_words = 0;

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Obtain hash index for the target word using the custom hash function
    node *cursor = table[hash(word)];
    // Traverse the linked list at the specified bucket index
    while (cursor != NULL)
    {
        // Case-insensitive string comparison
        if (strcasecmp(word, cursor->word) == 0)
        {
            return true;
        }
        cursor = cursor->next;
    }

    return false;
}

// Hashes word to a number (Custom logic)
unsigned int hash(const char *word)
{
    //Initial seed value
    unsigned long H = 3373;

    //Process input string character by character
    for (int i = 0; word[i] != '\0'; i++)
    {
        // Skip characters that are not alphabetic or single quotes
        if (!isalpha(word[i]) && word[i] != '\'')
        {
            continue;
        }

        // Custom bitwise arithmetic and character transformation
        H = (((H << 7) - H) - tolower(word[i])) ^ 0xFFFFFFFF;
    }

    // Map calculated value to table bounds
    H = H % N;
    return H;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    char tword[LENGTH + 1];

    // Attempt to open the dictionary file for reading
    FILE *open_dic = fopen(dictionary, "r");
    if (open_dic == NULL)
    {
        printf("Unable to open dictionary \n");
        return false;
    }

    // Read words sequentially until end of file (EOF)
    while (fscanf(open_dic, "%s", tword) != EOF)
    {
        // Allocate dynamic memory for new node
        node *nn = malloc(sizeof(node));
        if (nn == NULL)
        {
            printf("Unable to allocate memory for node \n");
            fclose(open_dic);
            return false;
        }

        // Compute hash index and store word in node
        unsigned int h_index = hash(tword);
        strcpy(nn->word, tword);

        // Prepend new node directly into the target bucket linked list
        nn->next = table[h_index];
        table[h_index] = nn;
        // Increment total loaded word count
        n_words++;
    }

    // Close dictionary file stream
    fclose(open_dic);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return n_words;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    node *cursor = NULL;
    node *tmp = NULL;

    // FIX: Iterate through all buckets up to N - 1 (changed from i < N - 1 to i < N)
    for (int i = 0; i < N; i++)
    {
        cursor = table[i];
        // Traverse and free all nodes inside the current bucket linked list
        if(cursor == NULL)
        {
            continue;
        }
        while(cursor != NULL)
        {
            tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }

    return true;
}
