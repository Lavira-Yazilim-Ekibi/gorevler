/*
 * AMAC:
 *   Ucus bilgisayarinin yer istasyonuna gonderecegi telemetri paketini
 *   olusturmak (pack), geri cozmek (unpack) ve sonucu dogrulamak.
 *
 * PLAN:
 *   1) Durum bayraklarini tek bir uint8_t icinde bit olarak tutmak
 *   2) Zaman, irtifa ve bayraklari 9 baytlik pakete yazmak (little endian)
 *   3) Paketi bayt bayt onaltilik yazdirmak
 *   4) Paketi geri cozup degerlerin ayni oldugunu gostermek
 *   5) Negatif irtifayla da denemek
 *   6) Struct'i dogrudan gondermenin boyut sorununu gostermek
 
 */

#include <stdio.h>    
#include <stdint.h>   /* uint8_t, uint32_t, int32_t */
#include <stddef.h>   /* offsetof: struct alaninin baslangictan uzakligi */
#include <string.h>   

#define PACKET_SIZE      9   /* 4 (zaman) + 4 (irtifa) + 1 (bayrak) */

/* Bayrak bit numaralari. Sayi yerine isim yazmak kodu okunur yapar. */
#define FLAG_LIFTOFF     0   /* kalkis algilandi */
#define FLAG_APOGEE      1   /* tepe noktasi algilandi */
#define FLAG_DROGUE      2   /* suruklenme parasutu acildi */
#define FLAG_MAIN_CHUTE  3   /* ana parasut acildi */

/* ---------------- ADIM 1: Bolum 1'deki bit fonksiyonlari ---------------- */

/* 8 bitlik degeri ikilik yazar. En soldaki bit (bit 7) once yazilir. */
void print_binary(uint8_t value)
{
    for (int i = 7; i >= 0; i--) {
        printf("%d", (value >> i) & 1);   /* i. biti en saga getir, al */
    }
    printf("\n");
}

/* Istenen biti 1 yapar, diger bitlere dokunmaz (OR + maske). */
uint8_t set_bit(uint8_t reg, uint8_t bit)
{
    return reg | (1U << bit);
}

/* ---------------- ADIM 2: pack (little endian) ---------------- */
/*
 * Sayilari bayt dizisine cevirir.
 * Little endian: her sayinin ONCE en kucuk (LSB) bayti yazilir.
 * Donus degeri: pakete yazilan bayt sayisi.
 */
uint8_t pack(uint8_t *buf, uint32_t time_ms, int32_t alt_cm, uint8_t flags)
{
    /* Negatif irtifa da bayt bayt ayrilabilsin diye ayni bitleri
     * isaretsiz sayi olarak ele aliyoruz. Bit deseni degismez. */
    uint32_t alt = (uint32_t)alt_cm;

    /* Zaman: sayiyi 8'er bit saga kaydirip her seferinde sadece en sagdaki
     * 8 biti (& 0xFF) alarak 4 bayta boluyoruz. */
    buf[0] =  time_ms        & 0xFF;   /* en kucuk bayt (LSB) ilk sirada */
    buf[1] = (time_ms >> 8)  & 0xFF;
    buf[2] = (time_ms >> 16) & 0xFF;
    buf[3] = (time_ms >> 24) & 0xFF;   /* en buyuk bayt (MSB) son sirada */

    /* Irtifa: ayni mantik */
    buf[4] =  alt        & 0xFF;
    buf[5] = (alt >> 8)  & 0xFF;
    buf[6] = (alt >> 16) & 0xFF;
    buf[7] = (alt >> 24) & 0xFF;

    /* Bayraklar zaten tek bayt, oldugu gibi yazilir. */
    buf[8] = flags;

    return PACKET_SIZE;
}

/* ---------------- ADIM 4: unpack ---------------- */
/*
 * Paketi tekrar sayilara cevirir. Fonksiyon uc deger uretecegi icin
 * (C'de tek deger dondurulur) sonuclari, adresini aldigimiz degiskenlere
 * yaziyoruz.
 */
void unpack(const uint8_t *buf, uint32_t *time_ms, int32_t *alt_cm, uint8_t *flags)
{
    /* Her bayti yerine kaydirip OR ile birlestiriyoruz (pack'in tersi).
     * (uint32_t) donusumu sart: yoksa buf[3] << 24 isleminde deger
     * int'in isaret bitine tasabilir ve davranis tanimsiz olur. */
    *time_ms =  (uint32_t)buf[0]
             | ((uint32_t)buf[1] << 8)
             | ((uint32_t)buf[2] << 16)
             | ((uint32_t)buf[3] << 24);

    uint32_t alt =  (uint32_t)buf[4]
                 | ((uint32_t)buf[5] << 8)
                 | ((uint32_t)buf[6] << 16)
                 | ((uint32_t)buf[7] << 24);

    /* Ayni 32 biti bu sefer isaretli oku: negatif irtifa geri gelir. */
    *alt_cm = (int32_t)alt;

    *flags = buf[8];
}

/* ---------------- ADIM 3: paketi onaltilik yazdirma ---------------- */
void print_hex(const uint8_t *buf, uint8_t len)
{
    for (uint8_t i = 0; i < len; i++) {
        printf("%02X ", buf[i]);   /* her bayt 2 haneli buyuk harfli hex */
    }
    printf("\n");
}

/* ---------------- ADIM 6: karsilastirma icin struct ---------------- */
typedef struct {
    uint32_t time_ms;   /* 4 bayt */
    int32_t  alt_cm;    /* 4 bayt */
    uint8_t  flags;     /* 1 bayt */
} TelemetryStruct;

/* Paketle, goster, coz, karsilastir. Adim 2-4-5'i tek fonksiyonda yapar. */
void test_roundtrip(uint32_t t, int32_t h, uint8_t f)
{
    uint8_t packet[PACKET_SIZE];
    uint32_t t2; int32_t h2; uint8_t f2;

    uint8_t n = pack(packet, t, h, f);

    printf("Girdi   : zaman=%u, irtifa=%d, bayrak=0x%02X\n",
           (unsigned int)t, (int)h, f);
    printf("Paket   : "); print_hex(packet, n);

    unpack(packet, &t2, &h2, &f2);

    printf("Cozulen : zaman=%u, irtifa=%d, bayrak=0x%02X\n",
           (unsigned int)t2, (int)h2, f2);
    printf("Ayni mi?  %s\n\n", (t == t2 && h == h2 && f == f2) ? "EVET" : "HAYIR");
}

int main(void)
{
    /* ---- ADIM 1: bayraklari sirayla set et, her adimda yazdir ---- */
    printf("--- 1) Durum bayraklari ---\n");
    uint8_t flags = 0;
    printf("Baslangic    : "); print_binary(flags);

    flags = set_bit(flags, FLAG_LIFTOFF);
    printf("Kalkis       : "); print_binary(flags);

    flags = set_bit(flags, FLAG_APOGEE);
    printf("Tepe noktasi : "); print_binary(flags);

    flags = set_bit(flags, FLAG_DROGUE);
    printf("Suruklenme   : "); print_binary(flags);

    flags = set_bit(flags, FLAG_MAIN_CHUTE);
    printf("Ana parasut  : "); print_binary(flags);

    /* ---- ADIM 2, 3, 4: paketle, yazdir, coz ---- */
    printf("\n--- 2) ve 3) Paketleme ve cozme (normal deger) ---\n");
    test_roundtrip(123456, 152345, flags);

    /* ---- ADIM 5: negatif irtifa ---- */
    printf("--- Ek test: NEGATIF irtifa ---\n");
    test_roundtrip(5000, -100, 0x03);

    /* ---- ADIM 6: struct ile karsilastirma ---- */
    printf("--- 4) Boyut karsilastirmasi ---\n");
    printf("Paket boyutu (pack)    : %u bayt\n", PACKET_SIZE);
    printf("sizeof(struct)         : %u bayt\n", (unsigned int)sizeof(TelemetryStruct));
    printf("time_ms konumu         : %u. bayt\n", (unsigned int)offsetof(TelemetryStruct, time_ms));
    printf("alt_cm konumu          : %u. bayt\n", (unsigned int)offsetof(TelemetryStruct, alt_cm));
    printf("flags konumu           : %u. bayt\n", (unsigned int)offsetof(TelemetryStruct, flags));

    /* Struct'i once tamamen 0'la: padding baytlari da 0 olur ve cikti
     * her calistirmada ayni gorunur. (Gercekte padding icerigi tanimsizdir.) */
    TelemetryStruct s;
    memset(&s, 0, sizeof(s));
    s.time_ms = 123456;
    s.alt_cm  = 152345;
    s.flags   = 0x0F;

    printf("Struct ham baytlari    : ");
    print_hex((const uint8_t *)&s, (uint8_t)sizeof(s));

    return 0;
}
