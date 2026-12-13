#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
int is_even(int number);
int half_if_even(int number, int *is_valid);
int track_odd_count(int number);
void print_step(int number, int even_flag, int half_value, int total_odd);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int count = 0;

    printf("Введіть кількість чисел для перевірки: ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Помилка: некоректна кількість чисел.\n");
        return 1;
    }

    for (int i = 0; i < count; ++i) {
        int value = 0;
        printf("\nВведіть число %d: ", i + 1);
        if (scanf("%d", &value) != 1) {
            printf("Помилка читання числа.\n");
            return 1;
        }

        int even_flag = is_even(value);
        int valid_half = 0;
        int half_value = half_if_even(value, &valid_half);
        int total_odd = track_odd_count(value);

        print_step(value, even_flag, valid_half ? half_value : 0, total_odd);
    }

    return 0;
}

int is_even(int number) {
    return (number % 2 == 0) ? 1 : 0;
}

int half_if_even(int number, int *is_valid) {
    if (is_even(number)) {
        if (is_valid != NULL) {
            *is_valid = 1;
        }
        return number / 2;
    }
    if (is_valid != NULL) {
        *is_valid = 0;
    }
    return 0;
}

int track_odd_count(int number) {
    static int odd_count = 0;
    if (!is_even(number)) {
        odd_count++;
    }
    return odd_count;
}

void print_step(int number, int even_flag, int half_value, int total_odd) {
    if (even_flag) {
        printf("Число %d парне. Результат ділення на 2: %d\n", number, half_value);
    } else {
        printf("Число %d непарне (ділення на 2 не виконується).\n", number);
    }
    printf("Накопичена кількість непарних чисел: %d\n", total_odd);
}