#include <stdio.h>

#define BUFFER_SIZE 256

int main() {
    char str[BUFFER_SIZE];

    printf("Enter a text string: ");
    if (fgets(str, sizeof(str), stdin) != NULL) {
        // 1. Manual scan to find and remove the trailing newline character from fgets
        int i = 0;
        while (str[i] != '\0' && str[i] != '\n') {
            i++;
        }
        str[i] = '\0'; // Replace newline with null-terminator

        // 2. Individual task logic (Variant 1): Count words separated by spaces
        int word_count = 0;
        int in_word = 0;
        int index = 0;

        while (str[index] != '\0') {
            if (str[index] != ' ' && str[index] != '\t') {
                if (!in_word) {
                    in_word = 1;
                    word_count++;
                }
            } else {
                in_word = 0;
            }
            index++;
        }

        // 3. Print results
        printf("Processed string: %s\n", str);
        printf("Total number of words: %d\n", word_count);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}