#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 15

int main() {
    int arr[SIZE];
    
    // Ініціалізація генератора випадкових чисел
    srand(time(NULL));

    // Заповнення масиву числами від -50 до 50
    for (int i = 0; i < SIZE; i++) {
        arr[i] = (rand() % 101) - 50;
    }

    // Вивід вихідного масиву
    printf("Initial array:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%4d ", arr[i]);
    }
    printf("\n\n");

    // --- ІНДИВІДУАЛЬНЕ ЗАВДАННЯ (Варіант 1) ---
    // 1. Пошук мінімального за модулем елемента (ініціалізація нульовим елементом)
    int min_abs_val = abs(arr[0]);
    int min_abs_index = 0;
    for (int i = 1; i < SIZE; i++) {
        if (abs(arr[i]) < min_abs_val) {
            min_abs_val = abs(arr[i]);
            min_abs_index = i;
        }
    }

    // 2. Пошук суми елементів, розташованих після першого від'ємного
    int first_negative_index = -1;
    for (int i = 0; i < SIZE; i++) {
        if (arr[i] < 0) {
            first_negative_index = i;
            break;
        }
    }

    long long sum_after_negative = 0;
    if (first_negative_index != -1 && first_negative_index < SIZE - 1) {
        for (int i = first_negative_index + 1; i < SIZE; i++) {
            sum_after_negative += arr[i];
        }
    }

    // Вивід результатів обчислень
    printf("--- COMPUTATION RESULTS ---\n");
    printf("Minimum absolute element: %d (value: %d, index: %d)\n", 
           min_abs_val, arr[min_abs_index], min_abs_index);

    if (first_negative_index != -1) {
        printf("First negative element: %d (at index %d)\n", 
               arr[first_negative_index], first_negative_index);
        printf("Sum of elements after first negative: %lld\n", sum_after_negative);
    } else {
        printf("No negative elements found in the array.\n");
    }

    return 0;
}