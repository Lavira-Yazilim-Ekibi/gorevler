/*
#include <stdio.h>
#include <stdint.h>

int main()
{
    printf("2-VERI TIPI BOYUTLARI VE TASMA\n");

    //temel stdint.h tiplerinin boyutlarý
    printf("char boyutu:%zu bayt\n",sizeof(char));
    printf("short boyutu:%zu bayt\n",sizeof(short));
    printf("int boyutu:%zu bayt\n",sizeof(int));
    printf("long boyutu:%zu bayt\n",sizeof(long));
    printf("uint8_t boyutu:%zu bayt\n",sizeof(uint8_t));
    printf("uint32_t boyutu:%zu bayt\n",sizeof(uint32_t));


    //uint8_t taþma (overflow) testi

    uint8_t sayi = 255;
    printf("Baslangic degeri (uint8_t): %u\n", sayi);

    sayi = sayi + 257; // 255 + 1 = 256 olamaz, 0'a taþar.
    printf("1 eklendikten sonraki deger: %u (Tasma olustu!)\n\n", sayi);

}

*/

/*
    #include <stdio.h>

// 1. Yanlýþ Yöntem (Pass-by-Value): Sadece yerel kopya deðiþir, aslý deðiþmez.
void degerDegistirHata(int x) {
    x = 100;
}

// 2. Doðru Yöntem (Pass-by-Reference): Pointer ile bellekteki adrese gidilir ve aslý deðiþtirilir.
void degeriGuncellePointer(int *ptr) {
    *ptr = 100; // ptr'nin gösterdiði adresteki deðeri 100 yap
}

int main() {
    printf("\n3-POINTER ILE DEGER DEGISTIRME\n");

    int sicaklik = 25;
    printf("Baslangic sicaklik degeri: %d\n", sicaklik);

    // Pointer kullanmadan deneme
    degerDegistirHata(sicaklik);
    printf("Pointer'siz fonksiyon sonrasi: %d (Degismedi)\n", sicaklik);

    // Pointer kullanarak deneme (& iþareti adres yollar)
    degeriGuncellePointer(&sicaklik);
    printf("Pointer'li fonksiyon sonrasi: %d (Degisti)\n\n", sicaklik);

    return 0;
}
*/

/*
#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t zaman_damgasi_ms; // 4 bayt (zaman damgasý ms)
    float basinc_pa;           // 4 bayt (basýnç Pa)
    float irtifa_m;            // 4 bayt (irtifa m)
    float ivme_x_g;            // 4 bayt (üç eksen ivme X)
    float ivme_y_g;            // 4 bayt (üç eksen ivme Y)
    float ivme_z_g;            // 4 bayt (üç eksen ivme Z)
} SensorVerisi;

int main() {
    printf("\n4-STRUCT VE PADDING\n");

    // Struct'ýn bellekte kapladýðý toplam alan
    size_t struct_boyutu = sizeof(SensorVerisi);
    printf("Struct'in sizeof boyutu: %zu bayt\n", struct_boyutu);

    // Alanlarýn ham boyutlarýnýn matematiksel toplamý
    size_t ham_toplam = sizeof(uint32_t) + (5 * sizeof(float));
    printf("Alanlarin ham boyutlari toplami: %zu bayt\n", ham_toplam);

    if (struct_boyutu == ham_toplam) {
        printf("Sonuc: Boyutlar esit, elemanlar tam hizalanmis (Padding yok).\n\n");
    } else {
        printf("Sonuc: Boyutlar farkli, islemci hizalamasi (Padding) nedeniyle bosluklar eklenmis.\n\n");
    }

    return 0;
}
*/



#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t timestamp_ms;//zaman damgasý,uçuþta hangi veri kronolojik olarak ne zaman alýndý?
    float altitude_m;
} UcusVerisi;

// Ardiþik 3 ölçüm düþüþ þartý ile apogee tespiti yapan fonksiyon
int apogeeTespitEt(UcusVerisi veriDizisi[], int boyut) {
    for (int i = 0; i < boyut - 2; i++) {
        // Eðer mevcut ölçüm, bir sonraki ve ondan sonraki ölçümden büyükse (ard arda 3 düþüþ)
        if (veriDizisi[i].altitude_m > veriDizisi[i+1].altitude_m &&
            veriDizisi[i+1].altitude_m > veriDizisi[i+2].altitude_m) {
            return i; // Tepe noktasýna ulaþýlan anýn indeksi
        }
    }
    return -1; // Bulunamadýysa
}

int main() {
    printf("\nMINI UYGULAMA: APOGEE TESPITI\n");


    UcusVerisi ucusKayitlari[] = {
        {100, 0.0f},
        {200, 50.0f},
        {300, 120.0f},
        {400, 115.0f}, // Gürültü (Tek seferlik düþüþ - algoritma bunu apogee sanmaz)
        {500, 180.0f},
        {600, 250.0f}, // Zirve Noktasý (Apogee)
        {700, 245.0f}, // 1. düþüþ
        {800, 235.0f}, // 2. düþüþ
        {900, 220.0f}  // 3. düþüþ -> Apogee kesinleþir
    };

    int diziBoyutu = sizeof(ucusKayitlari) / sizeof(ucusKayitlari[0]);
    int apogeeIndex = apogeeTespitEt(ucusKayitlari, diziBoyutu);

    if (apogeeIndex != -1) {
        printf("Apogee Tespit Edildi!\n");
        printf("Zaman: %u ms\n", ucusKayitlari[apogeeIndex].timestamp_ms);
        printf("Maksimum Irtifa: %.1f metre (Indeks: %d)\n", ucusKayitlari[apogeeIndex].altitude_m, apogeeIndex);
    } else {
        printf("Apogee tespit edilemedi.\n");
    }

    return 0;
}



















