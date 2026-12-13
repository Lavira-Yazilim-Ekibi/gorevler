#include <stdio.h>
#include <stdint.h>

//BMP280'den okunan 3 baytı tek bir 20 bitlik  basınç değerine birleştirir.
uint32_t combineBMP280(uint8_t msb,uint8_t lsb,uint8_t xlsb)
{
    uint32_t pressure=((uint8_t)msb<<12)|((uint32_t)lsb<<4)|(xlsb>>4);
    return pressure;
}

int main()
{
    //örnek sensör okuması
    uint8_t press_msb=0x55;//0xF7 register'ından okunan
    uint8_t press_lsb=0xA2;//0xF8 register'ından okunan
    uint8_t press_xlsb=0x80;//0xF9 register'ından okunan(üst 4 bit:0x8)


    uint32_t raw_pressure=combineBMP280(press_msb,press_lsb,press_xlsb);

    printf("BMP280 ham basinc degeri (Hex):0x%05X\n",raw_pressure);
    printf("BMP280 ham basinc degeri(Dec):%u\n",raw_pressure);


    return 0;
}
