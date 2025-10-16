#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_DICT_WORDS 100000
#define MAX_SOLUTIONS 1000
#define MAX_SOLUTION_LEN 1000

char dictionary[MAX_DICT_WORDS][MAX_WORD_LEN];
int dict_size = 0;
char solutions[MAX_SOLUTIONS][MAX_SOLUTION_LEN];
int solution_count = 0;

//reads the words from the dictionary file 
void load_dictionary() {
    FILE *fp = fopen("dictionary.txt", "r");
    if (fp == NULL) {
        printf("Error opening dictionary file\n");
        exit(1);
    }
    
    while (fgets(dictionary[dict_size], MAX_WORD_LEN, fp)) {
        dictionary[dict_size][strcspn(dictionary[dict_size], "\n")] = 0;
        for (int i = 0; dictionary[dict_size][i]; i++) {
            dictionary[dict_size][i] = tolower(dictionary[dict_size][i]);
        }
        dict_size++;
    }
    fclose(fp);
}

int is_valid_mapping(char *encoded, char *decoded, char mapping[26], int used[26]) {
    for (int i = 0; encoded[i]; i++) {
        int enc_idx = encoded[i] - 'a';
        int dec_idx = decoded[i] - 'a';
        
        if (mapping[enc_idx] != 0 && mapping[enc_idx] != decoded[i]) {
            return 0;
        }
        if (used[dec_idx] && mapping[enc_idx] != decoded[i]) {
            return 0;
        }
    }
    return 1;
}

void update_mapping(char *encoded, char *decoded, char mapping[26], int used[26]) {
    for (int i = 0; encoded[i]; i++) {
        int enc_idx = encoded[i] - 'a';
        int dec_idx = decoded[i] - 'a';
        mapping[enc_idx] = decoded[i];
        used[dec_idx] = 1;
    }
}

void clear_mapping(char *encoded, char *decoded, char mapping[26], int used[26]) {
    for (int i = 0; encoded[i]; i++) {
        int enc_idx = encoded[i] - 'a';
        int dec_idx = decoded[i] - 'a';
        mapping[enc_idx] = 0;
        used[dec_idx] = 0;
    }
}


void backtrack(char words[][MAX_WORD_LEN], int word_count, int word_idx, 
              char mapping[26], int used[26], char current[], int current_len) {
    if (word_idx == word_count) {
        strcpy(solutions[solution_count++], current);
        return;
    }
    
    int len = strlen(words[word_idx]);
    for (int i = 0; i < dict_size; i++) {
        if (strlen(dictionary[i]) == len) {
            if (is_valid_mapping(words[word_idx], dictionary[i], mapping, used)) {
                char mapping_backup[26];
                int used_backup[26];
                memcpy(mapping_backup, mapping, 26);
                memcpy(used_backup, used, 26 * sizeof(int));
                
                update_mapping(words[word_idx], dictionary[i], mapping, used);
                
                if (current_len > 0) {
                    current[current_len++] = ' ';
                }
                strcpy(current + current_len, dictionary[i]);
                
                backtrack(words, word_count, word_idx + 1, mapping, used, 
                         current, current_len + strlen(dictionary[i]));
                
                memcpy(mapping, mapping_backup, 26);
                memcpy(used, used_backup, 26 * sizeof(int));
                current[current_len] = '\0';
            }
        }
    }
}

//sorts the output and solutions alphabetically
int compare_strings(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

int main() {
    load_dictionary();
    
    char input[MAX_WORD_LEN];
    fgets(input, MAX_WORD_LEN, stdin);
    input[strcspn(input, "\n")] = 0;
    
    for (int i = 0; input[i]; i++) {
        input[i] = tolower(input[i]);
    }
    
    char words[100][MAX_WORD_LEN];
    int word_count = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        strcpy(words[word_count++], token);
        token = strtok(NULL, " ");
    }
    
    char mapping[26] = {0};
    int used[26] = {0};
    char current[MAX_SOLUTION_LEN] = {0};
    
    backtrack(words, word_count, 0, mapping, used, current, 0);
    
    qsort(solutions, solution_count, MAX_SOLUTION_LEN, compare_strings);
    
    printf("%d\n", solution_count);
    for (int i = 0; i < solution_count; i++) {
        printf("%s\n", solutions[i]);
    }
    
    return 0;
}
