#include <stdio.h>
#include <stdint.h>

#define FLAG_KALKIS         0  // Bit 0: Kalkis algilandi
#define FLAG_TEPE_NOKTASI   1  // Bit 1: Tepe noktasi (Apogee) algilandi
#define FLAG_SURUKLENME     2  // Bit 2: Suruklenme parasutu acildi
#define FLAG_ANA_PARASUT    3  // Bit 3: Ana parasut acildi

#define PAKET_BOYUTU        9  // 4 + 4 + 1 = 9 bayt

uint8_t bit_set(uint8_t reg, uint8_t bit) {
    return reg | (uint8_t)(1U << bit);
}

void print_binary(uint8_t val) {
    printf("0b");
    for (int i = 7; i >= 0; i--) {
        printf("%u", (val >> i) & 1U);
    }
}

// Verileri Little Endian sirasiyla 9 baytlik diziye paketler
void pack_telemetry(uint8_t *buf, uint32_t zaman_ms, int32_t irtifa_cm, uint8_t durum) {
    // Zaman (uint32_t -> 4 bayt, Little Endian)
    buf[0] = (uint8_t)(zaman_ms & 0xFFU);
    buf[1] = (uint8_t)((zaman_ms >> 8) & 0xFFU);
    buf[2] = (uint8_t)((zaman_ms >> 16) & 0xFFU);
    buf[3] = (uint8_t)((zaman_ms >> 24) & 0xFFU);

    // Irtifa (int32_t -> isaretsiz tiple guvenli kaydirma, 4 bayt, Little Endian)
    uint32_t u_irtifa = (uint32_t)irtifa_cm;
    buf[4] = (uint8_t)(u_irtifa & 0xFFU);
    buf[5] = (uint8_t)((u_irtifa >> 8) & 0xFFU);
    buf[6] = (uint8_t)((u_irtifa >> 16) & 0xFFU);
    buf[7] = (uint8_t)((u_irtifa >> 24) & 0xFFU);

    // Durum bayraklari (1 bayt)
    buf[8] = durum;
}

// 9 baytlik Little Endian diziden verileri geri cozer
void unpack_telemetry(const uint8_t *buf, uint32_t *zaman_ms, int32_t *irtifa_cm, uint8_t *durum) {
    *zaman_ms = ((uint32_t)buf[0]) |
                ((uint32_t)buf[1] << 8) |
                ((uint32_t)buf[2] << 16) |
                ((uint32_t)buf[3] << 24);

    uint32_t u_irtifa = ((uint32_t)buf[4]) |
                        ((uint32_t)buf[5] << 8) |
                        ((uint32_t)buf[6] << 16) |
                        ((uint32_t)buf[7] << 24);
    *irtifa_cm = (int32_t)u_irtifa;

    *durum = buf[8];
}

// Karsilastirma icin esdeger struct
struct TelemetryStruct {
    uint32_t zaman_ms;
    int32_t  irtifa_cm;
    uint8_t  durum;
};

int main(void) {
    // 1. Durum bayraklarini sirayla set etme
    uint8_t durum = 0x00;
    printf("--- Durum Bayraklari ---\n");
    printf("Baslangic         : "); print_binary(durum); printf(" (0x%02X)\n", durum);

    durum = bit_set(durum, FLAG_KALKIS);
    printf("Kalkis algilandi  : "); print_binary(durum); printf(" (0x%02X)\n", durum);

    durum = bit_set(durum, FLAG_TEPE_NOKTASI);
    printf("Tepe noktasi      : "); print_binary(durum); printf(" (0x%02X)\n", durum);

    durum = bit_set(durum, FLAG_SURUKLENME);
    printf("Suruklenme acildi : "); print_binary(durum); printf(" (0x%02X)\n", durum);

    durum = bit_set(durum, FLAG_ANA_PARASUT);
    printf("Ana parasut acildi: "); print_binary(durum); printf(" (0x%02X)\n\n", durum);

    // 2. Paketleme (Pack)
    uint32_t orijinal_zaman  = 125430;  // 0x0001E9F6 ms
    int32_t  orijinal_irtifa = 154200;  // 0x00025A58 cm (1542 m)
    uint8_t  paket[PAKET_BOYUTU];

    pack_telemetry(paket, orijinal_zaman, orijinal_irtifa, durum);

    printf("--- Paketlenmis Veri (%d Bayt, Little Endian) ---\n", PAKET_BOYUTU);
    for (int i = 0; i < PAKET_BOYUTU; i++) {
        printf("Bayt[%d]: 0x%02X\n", i, paket[i]);
    }
    printf("\n");

    // 3. Cozme (Unpack)
    uint32_t cozulen_zaman  = 0;
    int32_t  cozulen_irtifa = 0;
    uint8_t  cozulen_durum  = 0;

    unpack_telemetry(paket, &cozulen_zaman, &cozulen_irtifa, &cozulen_durum);

    printf("--- Cozulmus Veriler ---\n");
    printf("Zaman  : %u ms (Orijinal: %u ms)\n", cozulen_zaman, orijinal_zaman);
    printf("Irtifa : %d cm (Orijinal: %d cm)\n", cozulen_irtifa, orijinal_irtifa);
    printf("Durum  : "); print_binary(cozulen_durum); printf(" (0x%02X)\n\n", cozulen_durum);

    printf("Paket boyutu : %d bayt | sizeof(struct): %zu bayt\n",
           PAKET_BOYUTU, sizeof(struct TelemetryStruct));

    return 0;
}
