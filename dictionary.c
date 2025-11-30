// dictionary.c
// CS50 Pset: Speller (complete implementation)

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "dictionary.h"

// Choose a large number of buckets to reduce collisions.
// Use a prime-like value (not strictly necessary, but helpful).
// You can tune N based on performance/memory tradeoffs.
#define N 131071  // ~128k buckets

// Node for linked list in each bucket
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// Hash table
static node *table[N];

// Number of words loaded
static unsigned int word_count = 0;

// djb2 hash (case-insensitive)
// Returns an index in range [0, N-1]
unsigned int hash(const char *word)
{
    unsigned long hash = 5381;
    for (const char *p = word; *p != '\0'; p++)
    {
        // Lowercase character for case-insensitive hashing
        char c = *p;
        if (c >= 'A' && c <= 'Z')
        {
            c = c - 'A' + 'a';
        }
        // include apostrophe as a valid character
        hash = ((hash << 5) + hash) + (unsigned char)c; // hash * 33 + c
    }
    return (unsigned int)(hash % N);
}

// Returns true if word is in dictionary (case-insensitive), else false
bool check(const char *word)
{
    if (word == NULL)
    {
        return false;
    }

    unsigned int idx = hash(word);
    node *cursor = table[idx];
    while (cursor != NULL)
    {
        // Use case-insensitive compare
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        cursor = cursor->next;
    }
    return false;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open dictionary file
    FILE *file = fopen(dictionary, "r");
    if (file == NULL)
    {
        return false;
    }

    // Initialize table to NULL (static so already NULL, but safe)
    for (unsigned int i = 0; i < N; i++)
    {
        table[i] = NULL;
    }

    char buffer[LENGTH + 1];
    // Read words one-by-one
    while (fscanf(file, "%45s", buffer) == 1)
    {
        // Allocate new node
        node *new_node = malloc(sizeof(node));
        if (new_node == NULL)
        {
            // On allocation failure, unload what we've built and return false
            fclose(file);
            unload();
            return false;
        }

        // Copy word into node
        strncpy(new_node->word, buffer, LENGTH + 1);
        new_node->word[LENGTH] = '\0';
        new_node->next = NULL;

        // Hash word to obtain index
        unsigned int idx = hash(new_node->word);

        // Insert node at head of list for bucket idx
        new_node->next = table[idx];
        table[idx] = new_node;

        // Increment counter
        word_count++;
    }

    fclose(file);
    return true;
}

// Returns number of words loaded into dictionary
unsigned int size(void)
{
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (unsigned int i = 0; i < N; i++)
    {
        node *cursor = table[i];
        while (cursor != NULL)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
        table[i] = NULL;
    }
    word_count = 0;
    return true;
}
