#include <stdio.h>
#include <stdint.h>

/* İki baytı tek bir 16 bitlik sayıya birleştirir.
 * msb : yüksek bayt (sonucun sol yarısı)
 * lsb : düşük bayt  (sonucun sağ yarısı) */
uint16_t combine_bytes(uint8_t msb, uint8_t lsb)
{
    uint16_t high = (uint16_t)msb << 8;   /* 0x12 -> 0x1200 */
    return high | lsb;                    /* 0x1200 | 0x34 -> 0x1234 */
}

/* 16 bitlik sayıyı ikilik olarak yazar (bit 15'ten bit 0'a) */
void print_binary16(uint16_t value)
{
    for (int i = 15; i >= 0; i--) {
        printf("%d", (value >> i) & 1);
    }
    printf("\n");
}

int main(void)
{
    /* Örnek 1: MSB = 0x12, LSB = 0x34 */
    uint16_t a = combine_bytes(0x12, 0x34);
    printf("--- Ornek 1: MSB=0x12, LSB=0x34 ---\n");
    printf("Hex     : 0x%04X\n", a);
    printf("Onluk   : %u\n", a);
    printf("Ikilik  : "); print_binary16(a);

    /* Örnek 2: MSB = 0xFF, LSB = 0x38 */
    uint16_t u = combine_bytes(0xFF, 0x38);
    int16_t  s = (int16_t)u;     /* aynı bitler, işaretli yorum */

    printf("\n--- Ornek 2: MSB=0xFF, LSB=0x38 ---\n");
    printf("Ikilik          : "); print_binary16(u);
    printf("uint16_t olarak : %u\n", u);
    printf("int16_t olarak  : %d\n", s);

    return 0;
}
