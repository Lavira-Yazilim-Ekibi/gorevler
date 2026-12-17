#include <stdio.h>
#include <stdint.h>

/* BMP280 basınç ham değerini birleştirir (20 bit).
 * msb  : press_msb  register'ı, adres 0xF7 -> bit 19..12
 * lsb  : press_lsb  register'ı, adres 0xF8 -> bit 11..4
 * xlsb : press_xlsb register'ı, adres 0xF9 -> bit 3..0 (register'ın üst 4 biti) */
uint32_t combine_pressure(uint8_t msb, uint8_t lsb, uint8_t xlsb)
{
    uint32_t part_msb  = (uint32_t)msb  << 12;
    uint32_t part_lsb  = (uint32_t)lsb  << 4;
    uint32_t part_xlsb = (uint32_t)xlsb >> 4;

    return part_msb | part_lsb | part_xlsb;
}

int main(void)
{
    /* Sensörden okunmuş gibi davranan test değerleri */
    uint8_t data[3] = { 0x65, 0x5A, 0xC0 };   /* 0xF7, 0xF8, 0xF9 sırasıyla */

    uint32_t raw = combine_pressure(data[0], data[1], data[2]);

    printf("press_msb  (0xF7) = 0x%02X\n", data[0]);
    printf("press_lsb  (0xF8) = 0x%02X\n", data[1]);
    printf("press_xlsb (0xF9) = 0x%02X\n", data[2]);
    printf("msb  << 12 = 0x%05X\n", (unsigned int)((uint32_t)data[0] << 12));
    printf("lsb  << 4  = 0x%05X\n", (unsigned int)((uint32_t)data[1] << 4));
    printf("xlsb >> 4  = 0x%05X\n", (unsigned int)((uint32_t)data[2] >> 4));
    printf("Ham basinc : 0x%05X (%u)\n", (unsigned int)raw, (unsigned int)raw);

    return 0;
}
