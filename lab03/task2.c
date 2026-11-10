#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 4
#define COLS 4

int main() {
    int matrix[ROWS][COLS];
    
    // Ініціалізація генератора випадкових чисел
    srand(time(NULL));

    // Заповнення матриці за принципом Row-Major Order (зовнішній - рядки, внутрішній - стовпчики)
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = (rand() % 21) - 10; // Випадкові числа від -10 до 10
        }
    }

    // Вивід початкової матриці у вигляді акуратної таблиці
    printf("Matrix before processing:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");

    // --- ІНДИВІДУАЛЬНЕ ЗАВДАННЯ (Варіант 1) ---
    // 1. Знайти мінімальний елемент для кожної колонки
    printf("Minimum elements for each column:\n");
    for (int j = 0; j < COLS; j++) {
        int min_col_val = matrix[0][j];
        for (int i = 1; i < ROWS; i++) {
            if (matrix[i][j] < min_col_val) {
                min_col_val = matrix[i][j];
            }
        }
        printf("Column %d: %d\n", j, min_col_val);
    }
    printf("\n");

    // 2. Поміняти місцями перший і останній рядки матриці
    for (int j = 0; j < COLS; j++) {
        int temp = matrix[0][j];
        matrix[0][j] = matrix[ROWS - 1][j];
        matrix[ROWS - 1][j] = temp;
    }

    // Вивід матриці після обробки
    printf("Matrix after swapping first and last rows:\n");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%6d", matrix[i][j]);
        }
        printf("\n");
    }

    return 0;
}