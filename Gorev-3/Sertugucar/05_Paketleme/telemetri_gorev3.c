#include <stdio.h>   // printf: ekrana bilgi yazdirir.
#include <stdint.h>  // uint8_t, uint32_t, int32_t gibi sabit boyutlu turler.
#include <inttypes.h> // PRIu32 ve PRId32: 32 bit sayilari dogru yazdirir.
#include <limits.h>

/*
 * GOREV 3 - TELEMETRI PAKETI VE DURUM BAYRAKLARI
 *
 * Bu bir masaustu egitim ornegidir: gercek ucus donanimi kontrol etmez.
 * Protokol: zaman 4 bayt, irtifa 4 bayt, durum 1 bayt = toplam 9 bayt.
 * Cok baytli degerler little endian, yani dusuk anlamli bayt once gonderilir.
 * Irtifa paket icinde 32 bit iki'nin tumleyeni biciminde temsil edilir.
 */
#define PAKET_BOYUTU 9u
#define KALKIS_BITI 0u
#define TEPE_BITI 1u
#define SURUKLENME_BITI 2u
#define ANA_PARASUT_BITI 3u

// Birinci bolumdeki setBit ile ayni mantik: secilen biti 1 yapar.
// &durum ile adres verilir; *reg o adresteki asil degiskene ulasir.
void setBit(uint8_t *reg, uint8_t bit)
{
    if (bit < 8u) {
        *reg |= (uint8_t)(1u << bit); // OR diger bitleri degistirmez.
    }
}

// Degeri bit 7'den bit 0'a kadar gosterir: ornek 00000101.
void printBinary(uint8_t deger)
{
    for (int bit = 7; bit >= 0; --bit) {
        printf("%u", (unsigned)((deger >> bit) & 1u));
    }
}

// 32 bitlik sayiyi 4 ayri bayta boler, kucuk anlamli bayt once gelir.
void little_endian_yaz(uint8_t hedef[4], uint32_t deger)
{
    hedef[0] = (uint8_t)(deger & 0xFFu);         // bit 0-7
    hedef[1] = (uint8_t)((deger >> 8) & 0xFFu);  // bit 8-15
    hedef[2] = (uint8_t)((deger >> 16) & 0xFFu); // bit 16-23
    hedef[3] = (uint8_t)((deger >> 24) & 0xFFu); // bit 24-31
}

// Diziye koydugumuz dort bayti kaydirip OR ile bir sayida birlestiririz.
uint32_t little_endian_oku(const uint8_t kaynak[4])
{
    return (uint32_t)kaynak[0]
         | ((uint32_t)kaynak[1] << 8)
         | ((uint32_t)kaynak[2] << 16)
         | ((uint32_t)kaynak[3] << 24);
}

// Protokoldeki iki'nin tumleyeni bit desenini isaretli sayiya donusturur.
int32_t irtifa_coz(uint32_t ham)
{
    if (ham <= (uint32_t)INT32_MAX) {
        return (int32_t)ham; // Ust bit 0 ise deger sifir veya pozitiftir.
    }
    // Ust bit 1 ise 2^32 cikarilir: 0xFFFFFF38 - 2^32 = -200.
    return (int32_t)((int64_t)ham - INT64_C(4294967296));
}

// pack: uc bilgiyi 9 baytlik paket dizisinin belirli yerlerine koyar.
void pack(uint8_t paket[PAKET_BOYUTU], uint32_t zaman_ms,
          int32_t irtifa_cm, uint8_t durum)
{
    little_endian_yaz(&paket[0], zaman_ms);          // Bayt 0-3: zaman.
    // Isaretli -> isaretsiz donusum 2^32 modulune gore tanimlidir.
    little_endian_yaz(&paket[4], (uint32_t)irtifa_cm); // Bayt 4-7: irtifa.
    paket[8] = durum;                                // Bayt 8: bayraklar.
}

// unpack: paket baytlarini okur; sonuc adreslerine asil degerleri yazar.
void unpack(const uint8_t paket[PAKET_BOYUTU], uint32_t *zaman_ms,
            int32_t *irtifa_cm, uint8_t *durum)
{
    *zaman_ms = little_endian_oku(&paket[0]);
    *irtifa_cm = irtifa_coz(little_endian_oku(&paket[4]));
    *durum = paket[8];
}

int main(void)
{
    uint8_t durum = 0u; // Baslangicta butun bayraklar kapali: 00000000.
    printf("Baslangic:            "); printBinary(durum); puts("");

    setBit(&durum, KALKIS_BITI);
    printf("Kalkis:               "); printBinary(durum); puts("");
    setBit(&durum, TEPE_BITI);
    printf("Tepe noktasi:         "); printBinary(durum); puts("");
    setBit(&durum, SURUKLENME_BITI);
    printf("Suruklenme parasutu:  "); printBinary(durum); puts("");
    setBit(&durum, ANA_PARASUT_BITI);
    printf("Ana parasut:          "); printBinary(durum); puts("");

    // -200 cm, negatif isaretli verinin de geri cozuldugunu gosteren ornektir.
    uint32_t zaman = 1000u;
    int32_t irtifa = -200;
    uint8_t paket[PAKET_BOYUTU];
    pack(paket, zaman, irtifa, durum);

    printf("\nPaket boyutu: %u bayt\n", (unsigned)PAKET_BOYUTU);
    printf("Paket (hex): ");
    for (unsigned i = 0; i < PAKET_BOYUTU; ++i) {
        printf("%02X ", (unsigned)paket[i]); // %02X: iki haneli hexadecimal.
    }
    puts("");

    uint32_t cozum_zaman = 0u;
    int32_t cozum_irtifa = 0;
    uint8_t cozum_durum = 0u;
    unpack(paket, &cozum_zaman, &cozum_irtifa, &cozum_durum);

    printf("Cozulen zaman:  %" PRIu32 " ms\n", cozum_zaman);
    printf("Cozulen irtifa: %" PRId32 " cm\n", cozum_irtifa);
    printf("Cozulen durum:  "); printBinary(cozum_durum); puts("");

    // Baslangic ve cozulmus degerlerin UCUNU de karsilastir.
    if (zaman == cozum_zaman && irtifa == cozum_irtifa && durum == cozum_durum) {
        puts("Sonuc: Tum veriler ayni, paketleme ve cozme basarili.");
        return 0;
    }
    puts("Sonuc: Veriler eslesmedi!");
    return 1;
}

/*
 * Neden struct'i oldugu gibi gondermiyoruz?
 * Derleyici hizalama icin alanlar arasina veya sona padding ekleyebilir;
 * boyut 9 bayttan buyuk olabilir. Ayrica sistemlerin bayt sirasi degisebilir.
 * Yukaridaki pack/unpack her alanin yerini ve bayt sirasini acikca belirler.
 * Gercek sistemlerde ayrica paket uzunlugu, butunluk, surum ve hata kontrolu
 * gibi ihtiyaclar tasarlanmalidir; bu kod yalnizca gorevin temel ornegidir.
 */

