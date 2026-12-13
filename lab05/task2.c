#include <stdio.h>
#include <stdint.h>

void configure_register(uint32_t *reg) {
    if (reg == NULL) {
        return;
    }

    *reg |= (1U << 13);
    *reg &= ~(1U << 4);
    *reg ^= (1U << 11);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos) {
    if (reg == NULL || bit_pos >= 32U) {
        return -1;
    }
    return (int)((*reg >> bit_pos) & 1U);
}

static void print_bits(uint32_t value) {
    for (int bit = 31; bit >= 0; bit--) {
        putchar((value & (1U << bit)) ? '1' : '0');
        if (bit % 4 == 0 && bit != 0) {
            putchar('_');
        }
    }
}

int main(void) {
    uint32_t ctrl_reg = (1U << 29) | (1U << 11) | (1U << 4) | 0x03U;

    printf("Before: 0x%08X | ", ctrl_reg);
    print_bits(ctrl_reg);
    printf(" | bit29=%d\n", check_status_flag(&ctrl_reg, 29U));

    configure_register(&ctrl_reg);

    printf("After:  0x%08X | ", ctrl_reg);
    print_bits(ctrl_reg);
    printf(" | bit29=%d\n", check_status_flag(&ctrl_reg, 29U));

    return 0;
}