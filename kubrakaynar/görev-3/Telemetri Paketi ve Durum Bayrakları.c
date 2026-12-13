#include <stdio.h>
#include <stdint.h>

int main()
{
    printf("-------1. Durum Bayraklari Asamasi----\n");
    uint8_t durum_bayraklari=0x00;


    //Bitleri sýrayla set edelim
    durum_bayraklari|=(1<<0);//Bit:0 Kalkýþ
    printf("Kalkis algilandi,Bayraklar(Hex):0x%02X\n",durum_bayraklari);

    durum_bayraklari|=(1<<1);//bit:1 tepe noktasý
    printf("Tepe noktasi algilandi.Bayraklar(Hex):0x%02X\n",durum_bayraklari);

    durum_bayraklari|=(1<<2);//bit:2 sürüklenme paraþütü
    printf("suruklenme parasutu acildi,Bayraklar(Hex):0x02X\n",durum_bayraklari);

    durum_bayraklari |= (1 << 3); // Bit 3: Ana paraþüt açýldý
    printf("Ana parasut acildi, Bayraklar (Hex): 0x%02X\n\n", durum_bayraklari);

    printf("--- 2. Paketleme (Pack) Asamasi ---\n");
    uint32_t zaman_ms = 125000;      // Örn: 125000 ms
    int32_t irtifa_cm  = 4520;       // Örn: 4520 cm (45.2 metre)

    uint8_t paket[9]; // 4 bayt zaman + 4 bayt irtifa + 1 bayt durum = 9 bayt

    // Little Endian sýrayla bayt bayt diziye yerleþtirme (Pointer veya kaydýrma ile)
    // Zaman (uint32_t) -> 4 bayt
    paket[0] = (uint8_t)(zaman_ms & 0xFF);
    paket[1] = (uint8_t)((zaman_ms >> 8) & 0xFF);
    paket[2] = (uint8_t)((zaman_ms >> 16) & 0xFF);
    paket[3] = (uint8_t)((zaman_ms >> 24) & 0xFF);

    // Ýrtifa (int32_t) -> 4 bayt
    paket[4] = (uint8_t)(irtifa_cm & 0xFF);
    paket[5] = (uint8_t)((irtifa_cm >> 8) & 0xFF);
    paket[6] = (uint8_t)((irtifa_cm >> 16) & 0xFF);
    paket[7] = (uint8_t)((irtifa_cm >> 24) & 0xFF);

    // Durum Bayraklarý -> 1 bayt
    paket[8] = durum_bayraklari;

    printf("Olusan Telemetri Paketi (Hex Baytlar):\n");
    for(int i = 0; i < 9; i++) {
        printf("0x%02X ", paket[i]);
    }
    printf("\n\n");


    printf("--- 3. Cozme (Unpack) Asamasi ---\n");
    uint32_t cozulmus_zaman = 0;
    int32_t cozulmus_irtifa = 0;
    uint8_t cozulmus_bayraklar = 0;

    // Paketten geri okuma (Little Endian birleþtirme)
    cozulmus_zaman = ((uint32_t)paket[3] << 24) |
                     ((uint32_t)paket[2] << 16) |
                     ((uint32_t)paket[1] << 8)  |
                     (uint32_t)paket[0];

    cozulmus_irtifa = ((int32_t)paket[7] << 24) |
                      ((int32_t)paket[6] << 16) |
                      ((int32_t)paket[5] << 8)  |
                      (int32_t)paket[4];

    cozulmus_bayraklar = paket[8];

    printf("Cozulen Zaman (ms): %u\n", cozulmus_zaman);
    printf("Cozulen Irtifa (cm): %d\n", cozulmus_irtifa);
    printf("Cozulen Durum Bayraklari (Hex): 0x%02X\n", cozulmus_bayraklar);

    return 0;
}



