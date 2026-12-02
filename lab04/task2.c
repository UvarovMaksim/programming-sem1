#include <stdint.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
uint32_t set_bit(uint32_t reg, unsigned int bit_pos);
uint32_t clear_bit(uint32_t reg, unsigned int bit_pos);
uint32_t toggle_bit(uint32_t reg, unsigned int bit_pos);
unsigned int check_bit(uint32_t reg, unsigned int bit_pos);
void print_binary(uint32_t reg);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    /* Початковий стан регістра: увімкнені біти 27 (0x08000000) та 8 (0x00000100) */
    uint32_t reg = 0x08000100U;

    printf("Початковий стан регістра (0x%08X):\n", reg);
    print_binary(reg);

    /* 1. Встановити біт 13 */
    reg = set_bit(reg, 13U);
    printf("\nПісля встановлення біта 13 (0x%08X):\n", reg);
    print_binary(reg);

    /* 2. Скинути біт 8 */
    reg = clear_bit(reg, 8U);
    printf("\nПісля скидання біта 8 (0x%08X):\n", reg);
    print_binary(reg);

    /* 3. Інвертувати біт 2 */
    reg = toggle_bit(reg, 2U);
    printf("\nПісля інвертування біта 2 (0x%08X):\n", reg);
    print_binary(reg);

    /* 4. Перевірити стан біта 27 */
    unsigned int bit27 = check_bit(reg, 27U);
    printf("\nСтан біта 27: %u\n", bit27);

    return 0;
}

uint32_t set_bit(uint32_t reg, unsigned int bit_pos) {
    if (bit_pos >= 32U) {
        return reg;
    }
    return reg | (1U << bit_pos);
}

uint32_t clear_bit(uint32_t reg, unsigned int bit_pos) {
    if (bit_pos >= 32U) {
        return reg;
    }
    return reg & ~(1U << bit_pos);
}

uint32_t toggle_bit(uint32_t reg, unsigned int bit_pos) {
    if (bit_pos >= 32U) {
        return reg;
    }
    return reg ^ (1U << bit_pos);
}

unsigned int check_bit(uint32_t reg, unsigned int bit_pos) {
    if (bit_pos >= 32U) {
        return 0U;
    }
    return (reg >> bit_pos) & 1U;
}

void print_binary(uint32_t reg) {
    for (int i = 31; i >= 0; --i) {
        printf("%u", (reg >> i) & 1U);
        if (i > 0 && i % 4 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}