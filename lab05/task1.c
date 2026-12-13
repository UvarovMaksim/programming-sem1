#include <stdio.h>
#include <math.h>

int process_floats(const double *a, const double *b,
                   double *out_first, double *out_second) {
    if (a == NULL || b == NULL || out_first == NULL || out_second == NULL) {
        return 0;
    }
    if (isnan(*a) || isnan(*b) || isinf(*a) || isinf(*b)) {
        return 0;
    }

    if (*a >= *b) {
        *out_first = (*a) * 2.0;
        *out_second = (*b) / 2.0;
    } else {
        *out_first = (*a) / 2.0;
        *out_second = (*b) * 2.0;
    }

    return 1;
}

int main(void) {
    double x = 8.0;
    double y = 20.0;
    double res_x = 0.0;
    double res_y = 0.0;

    if (!process_floats(&x, &y, &res_x, &res_y)) {
        printf("Error\n");
        return 1;
    }

    printf("x: %.2f -> %.2f\n", x, res_x);
    printf("y: %.2f -> %.2f\n", y, res_y);

    return 0;
}