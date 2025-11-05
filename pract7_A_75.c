#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define MAX_WORD_LEN 100

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
} TrieNode;

TrieNode *getNode(void) {
    TrieNode *node = (TrieNode*) malloc(sizeof(TrieNode));
    if (!node) { perror("malloc"); exit(EXIT_FAILURE); }
    node->isEndOfWord = 0;
    for (int i = 0; i < ALPHABET_SIZE; ++i) node->children[i] = NULL;
    return node;
}

void normalize_word(char *s) {
    // convert letters to lowercase and strip non-alpha chars at ends
    int i = 0, j = 0;
    char tmp[MAX_WORD_LEN];
    while (s[i] && j < MAX_WORD_LEN-1) {
        if (isalpha((unsigned char)s[i])) tmp[j++] = tolower((unsigned char)s[i]);
        i++;
    }
    tmp[j] = '\0';
    strcpy(s, tmp);
}

void insert_word(TrieNode *root, const char *word_in) {
    char word[MAX_WORD_LEN];
    strncpy(word, word_in, MAX_WORD_LEN-1);
    word[MAX_WORD_LEN-1] = '\0';
    normalize_word(word);
    if (strlen(word) == 0) return;

    TrieNode *p = root;
    for (size_t i = 0; i < strlen(word); ++i) {
        int idx = word[i] - 'a';
        if (idx < 0 || idx >= ALPHABET_SIZE) return; // safety
        if (!p->children[idx]) p->children[idx] = getNode();
        p = p->children[idx];
    }
    p->isEndOfWord = 1;
}

int search_word(TrieNode *root, const char *word_in) {
    char word[MAX_WORD_LEN];
    strncpy(word, word_in, MAX_WORD_LEN-1);
    word[MAX_WORD_LEN-1] = '\0';
    normalize_word(word);
    if (strlen(word) == 0) return 0;

    TrieNode *p = root;
    for (size_t i = 0; i < strlen(word); ++i) {
        int idx = word[i] - 'a';
        if (idx < 0 || idx >= ALPHABET_SIZE) return 0;
        if (!p->children[idx]) return 0;
        p = p->children[idx];
    }
    return (p != NULL && p->isEndOfWord);
}

int main(void) {
    const char *filename = "keys.txt";
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        // create default keys.txt if missing
        fp = fopen(filename, "w");
        if (fp == NULL) {
            perror("Error creating keys.txt");
            return 1;
        }
        const char *default_words =
            "and\tbat\tball\tbook\tcot\tcotton\tinternet\tinterview\tjoy\tjob\tKing\tLion\tman\tmango\tmanage\n";
        fputs(default_words, fp);
        fclose(fp);
        printf("keys.txt not found — created default keys.txt in current directory.\n");
        fp = fopen(filename, "r");
        if (fp == NULL) { perror("Error reopening keys.txt"); return 1; }
    }

    TrieNode *root_file = getNode();
    char buf[MAX_WORD_LEN];
    int fileWordCount = 0;
    // Read tokens (whitespace separated, tabs/newlines/spaces)
    while (fscanf(fp, "%99s", buf) == 1) {
        insert_word(root_file, buf);
        fileWordCount++;
        if (fileWordCount >= 1000) break; // safety cap
    }
    fclose(fp);
    if (fileWordCount == 0) {
        printf("Warning: keys.txt is empty.\n");
    } else {
        printf("Loaded %d words from %s into Trie.\n", fileWordCount, filename);
    }

    // (i) Search a word from the user (file trie)
    printf("\n(i) Enter word to search (searching file-inserted trie): ");
    if (scanf("%99s", buf) != 1) { printf("No input.\n"); return 0; }
    if (search_word(root_file, buf)) printf("Found!\n"); else printf("Not Found!\n");

    // (ii) Insert words from a char array and search user input there
    TrieNode *root_array = getNode();
    const char *arrWords[] = {"cat", "car", "care", "dog", "door"};
    int arrCount = sizeof(arrWords) / sizeof(arrWords[0]);
    for (int i = 0; i < arrCount; ++i) insert_word(root_array, (char*)arrWords[i]);

    printf("\n(ii) Enter word to search (searching char-array trie): ");
    if (scanf("%99s", buf) != 1) { printf("No input.\n"); return 0; }
    if (search_word(root_array, buf)) printf("Found!\n"); else printf("Not Found!\n");

    // (iii) Search file keys in char-array trie
    printf("\n(iii) Searching file keys inside char-array trie:\n");
    // Re-open keys.txt to iterate tokens (safer than storing earlier)
    fp = fopen(filename, "r");
    if (!fp) { perror("Reopen keys.txt"); return 1; }
    while (fscanf(fp, "%99s", buf) == 1) {
        if (search_word(root_array, buf)) printf("%s -> Found\n", buf);
        else printf("%s -> Not Found\n", buf);
    }
    fclose(fp);

    return 0;
}
