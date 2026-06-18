#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to split text into words (separator: space)
char** Analyzer(char* P, int* word_count) {
    if (P == NULL) {
        *word_count = 0;
        return NULL;
    }
    
    // Count words
    int count = 0;
    char* temp = strdup(P);
    char* token = strtok(temp, " ");
    while (token != NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    free(temp);
    
    // Allocate array of strings
    char** words = (char**)malloc(count * sizeof(char*));
    if (words == NULL) {
        *word_count = 0;
        return NULL;
    }
    
    // Extract words
    temp = strdup(P);
    int index = 0;
    token = strtok(temp, " ");
    while (token != NULL) {
        words[index] = (char*)malloc((strlen(token) + 1) * sizeof(char));
        strcpy(words[index], token);
        index++;
        token = strtok(NULL, " ");
    }
    free(temp);
    
    *word_count = count;
    return words;
}

// Helper function to free the allocated memory
void free_words(char** words, int word_count) {
    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
    free(words);
}

// Example usage
int main() {
    char P[] = "lexical analyzer, and syntactic";
    int word_count;
    char** words = Analyzer(P, &word_count);
    
    printf("Words found:\n");
    for (int i = 0; i < word_count; i++) {
        printf("[%d] %s\n", i, words[i]);
    }
    
    free_words(words, word_count);
    return 0;
}