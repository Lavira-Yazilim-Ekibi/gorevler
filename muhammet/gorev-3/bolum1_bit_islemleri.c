#include <stdio.h>
#include <stdint.h>

// Belirli bir biti 1 yapar (OR + maske)
uint8_t bit_set(uint8_t reg, uint8_t bit) {
    return reg | (uint8_t)(1U << bit);
}

// Belirli bir biti 0 yapar (AND + terslenmis maske)
uint8_t bit_clear(uint8_t reg, uint8_t bit) {
    return reg & (uint8_t)(~(1U << bit));
}

// Belirli bir biti tersine cevirir (XOR + maske)
uint8_t bit_toggle(uint8_t reg, uint8_t bit) {
    return reg ^ (uint8_t)(1U << bit);
}

// Belirli bir bitin degerini (0 veya 1) okur
uint8_t bit_read(uint8_t reg, uint8_t bit) {
    return (reg >> bit) & 1U;
}

// 8 bitlik degeri ikilik formatta yazdirir
void print_binary(uint8_t val) {
    printf("0b");
    for (int i = 7; i >= 0; i--) {
        printf("%u", (val >> i) & 1U);
    }
}

int main(void) {
    uint8_t reg = 0x00;

    printf("Baslangic        : "); print_binary(reg); printf(" (0x%02X)\n", reg);

    reg = bit_set(reg, 2);
    printf("Bit 2 set        : "); print_binary(reg); printf(" (0x%02X)\n", reg);

    reg = bit_set(reg, 5);
    printf("Bit 5 set        : "); print_binary(reg); printf(" (0x%02X)\n", reg);

    reg = bit_toggle(reg, 2);
    printf("Bit 2 toggle     : "); print_binary(reg); printf(" (0x%02X)\n", reg);

    reg = bit_clear(reg, 5);
    printf("Bit 5 clear      : "); print_binary(reg); printf(" (0x%02X)\n", reg);

    reg = bit_set(reg, 7);
    printf("Bit 7 set        : "); print_binary(reg); printf(" (0x%02X)\n", reg);
    printf("Bit 7 okunan     : %u\n", bit_read(reg, 7));
    printf("Bit 2 okunan     : %u\n", bit_read(reg, 2));

    return 0;
}
