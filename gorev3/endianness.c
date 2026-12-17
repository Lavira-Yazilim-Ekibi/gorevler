#include <stdio.h>   
#include <stdint.h>  

int main(void)
{
    // 32 bitlik bir değişken. Değeri 0x12345678.
    // Bu sayı bellekte 4 ardışık bayt yer kaplar.
    uint32_t value = 0x12345678;

    // &value: değişkenin bellekteki ADRESİ (başlangıç kutusunun adresi).
    // (uint8_t *): "bu adrese 1'er baytlık bakışla bak" demek.
    // Normalde &value, 4 baytı birden gören bir gösterici olurdu.
    // uint8_t * yapınca bellek 1 baytlık kutular olarak görünür.
    uint8_t *p = (uint8_t *)&value;

    // 4 baytın hepsini sırayla yazdır.
    for (int i = 0; i < 4; i++) {
        // p + i : başlangıç adresinden i kutu ileri git
        // p[i]  : o kutudaki baytın değeri
        // %p    : adresi yazdırır
        // %02X  : değeri iki haneli büyük harf onaltılık yazar (örn. 0x78)
        printf("Adres %p : 0x%02X\n", (void *)(p + i), p[i]);
    }

    return 0;
}
