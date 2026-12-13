#include <stdio.h>
#include <stddef.h>

void scale_negatives(int *start_ptr, size_t len) {
    if (start_ptr == NULL || len == 0U) {
        return;
    }

    int * const end_ptr = start_ptr + len;
    for (int *ptr = start_ptr; ptr < end_ptr; ptr++) {
        if (*ptr < 0) {
            *ptr = (*ptr) * (-1);
        }
    }
}

void print_array(const int *start_ptr, size_t len) {
    if (start_ptr == NULL) {
        return;
    }

    const int * const end_ptr = start_ptr + len;
    for (const int *ptr = start_ptr; ptr < end_ptr; ptr++) {
        printf("%d ", *ptr);
    }
    printf("\n");
}

int main(void) {
    int data[] = {5, -12, 0, -3, 9, -25, 14};
    size_t len = sizeof(data) / sizeof(*data);

    printf("Initial: ");
    print_array(data, len);

    scale_negatives(data, len);

    printf("Updated: ");
    print_array(data, len);

    return 0;
}