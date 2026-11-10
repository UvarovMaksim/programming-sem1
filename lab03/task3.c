#include <stdio.h>

#define BUFFER_SIZE 256

int main() {
    char str[BUFFER_SIZE];

    printf("Enter a text string: ");
    if (fgets(str, sizeof(str), stdin) != NULL) {
        // 1. Ручний пошук та видалення символу нового рядка '\n', який додає fgets
        int i = 0;
        while (str[i] != '\0' && str[i] != '\n') {
            i++;
        }
        str[i] = '\0'; // Заміна символу переходу на нуль-термінатор

        // 2. Логіка індивідуального завдання (Варіант 1): Підрахунок слів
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

        // 3. Вивід результатів
        printf("Processed string: %s\n", str);
        printf("Total number of words: %d\n", word_count);
    } else {
        printf("Error reading input.\n");
    }

    return 0;
}