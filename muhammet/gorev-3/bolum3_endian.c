#include <stdio.h>
#include <stdint.h>

int main(void) {
    uint32_t sayi = 0x12345678;
    uint8_t *ptr = (uint8_t *)&sayi;

    printf("Sayi: 0x%08X\n", sayi);
    for (int i = 0; i < 4; i++) {
        printf("Adres: %p -> Bayt[%d]: 0x%02X\n", (void *)(ptr + i), i, ptr[i]);
    }

    if (ptr[0] == 0x78) {
        printf("Sonuc: Bu bilgisayar LITTLE ENDIAN mimarisindedir.\n");
    } else if (ptr[0] == 0x12) {
        printf("Sonuc: Bu bilgisayar BIG ENDIAN mimarisindedir.\n");
    }

    return 0;
}
