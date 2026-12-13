#include <stdint.h>
#include <stdio.h>
#ifdef _WIN32
#include <windows.h>
#endif

/* Прототипи функцій */
uint16_t pack_weather(int pressure_offset, unsigned int humidity, unsigned int storm_alert);
void unpack_weather(uint16_t packet, int *pressure_offset, unsigned int *humidity, unsigned int *storm_alert);

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int in_pressure = -32;          /* Зміщення тиску (-256..255) */
    unsigned int in_humidity = 54U; /* Вологість у межах 6 біт (0..63) */
    unsigned int in_storm = 1U;     /* Сигнал штормового попередження (0/1) */

    uint16_t packet = pack_weather(in_pressure, in_humidity, in_storm);

    int out_pressure = 0;
    unsigned int out_humidity = 0U;
    unsigned int out_storm = 0U;

    unpack_weather(packet, &out_pressure, &out_humidity, &out_storm);

    printf("Вхідні параметри: тиск=%d, вологість=%u, шторм=%u\n",
           in_pressure, in_humidity, in_storm);
    printf("Запакований пакет (HEX): 0x%04X\n", packet);
    printf("Розпаковані параметри: тиск=%d, вологість=%u, шторм=%u\n",
           out_pressure, out_humidity, out_storm);

    if (in_pressure == out_pressure &&
        in_humidity == out_humidity &&
        in_storm == out_storm) {
        printf("Статус: параметри після розпакування повністю збігаються.\n");
    } else {
        printf("Увага: параметри відрізняються.\n");
    }

    return 0;
}

uint16_t pack_weather(int pressure_offset, unsigned int humidity, unsigned int storm_alert) {
    uint16_t p_bits = (uint16_t)pressure_offset & 0x01FFU;      /* біти 0..8 */
    uint16_t h_bits = (uint16_t)(humidity & 0x003FU) << 9;      /* біти 9..14 */
    uint16_t s_bits = (uint16_t)(storm_alert & 0x0001U) << 15;  /* біт 15 */

    return (uint16_t)(p_bits | h_bits | s_bits);
}

void unpack_weather(uint16_t packet, int *pressure_offset, unsigned int *humidity, unsigned int *storm_alert) {
    uint16_t raw_p = packet & 0x01FFU;
    if (raw_p & 0x0100U) {
        *pressure_offset = (int)(raw_p | ~0x01FFU);
    } else {
        *pressure_offset = (int)raw_p;
    }

    *humidity = (unsigned int)((packet >> 9) & 0x003FU);
    *storm_alert = (unsigned int)((packet >> 15) & 0x0001U);
}