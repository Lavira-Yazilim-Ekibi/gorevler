#include <stdio.h>
#include <stdint.h>

// MSB ve LSB iki bayti tek bir 16-bit degere birlestirir
uint16_t combine_16bit(uint8_t msb, uint8_t lsb) {
    return (uint16_t)(((uint16_t)msb << 8) | (uint16_t)lsb);
}

// BMP280 20-bit ham basinc birlestirme (0xF7: msb, 0xF8: lsb, 0xF9: xlsb[7:4])
uint32_t bmp280_combine_pressure(uint8_t msb, uint8_t lsb, uint8_t xlsb) {
    return ((uint32_t)msb << 12) | ((uint32_t)lsb << 4) | ((uint32_t)xlsb >> 4);
}

int main(void) {
    // 1. Test: MSB=0x12, LSB=0x34
    uint16_t val1 = combine_16bit(0x12, 0x34);
    printf("0x12 ve 0x34 birlesimi -> Hex: 0x%04X | Dec: %u\n", val1, val1);

    // 2. Test: MSB=0xFF, LSB=0x38 (isaretsiz vs isaretli)
    uint16_t raw_u16 = combine_16bit(0xFF, 0x38);
    int16_t  raw_i16 = (int16_t)raw_u16;
    printf("0xFF ve 0x38 -> Hex: 0x%04X | uint16_t: %u | int16_t: %d\n",
           raw_u16, raw_u16, raw_i16);

    // 3. Test: BMP280 ornek 20-bit basinc register degerleri
    // press_msb=0x55 (0xF7), press_lsb=0x20 (0xF8), press_xlsb=0x40 (0xF9, ust 4 bit = 0x4)
    uint8_t press_msb  = 0x55;
    uint8_t press_lsb  = 0x20;
    uint8_t press_xlsb = 0x40;
    uint32_t raw_press = bmp280_combine_pressure(press_msb, press_lsb, press_xlsb);
    printf("BMP280 Ham Basinc (20-bit) -> Hex: 0x%05X | Dec: %u\n", raw_press, raw_press);

    return 0;
}
