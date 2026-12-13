#include <stdio.h>
#include <stdint.h>

   /*UYGULAMA_1*/


  //  255 + 1 (uint8_t):8-bit iþaretsiz bir tam sayý tipidir.Alabileceði en büyük deðer 255
// tir.1 eklendiðinde deðer 256 ya çýkamaz taþma nedenyiyle baþa sarýp 0 olur.
// uçuþ bilgisayarýnda sayaç,zaman veya sensör/irtifa deðerindeböyle bir taþma olursa ani sýçramalara ve yanlýþ kararlara yol açabilir.



int main(void) {
    printf("sizeof(short)=%zu, sizeof(int)=%zu, sizeof(long)=%zu\n",
           sizeof(short), sizeof(int), sizeof(long));

    uint8_t x = 255;
    x = (uint8_t)(x + 1); // 0 olarak sarar
    printf("255 + 1 (uint8_t) = %u\n", x);
    return 0;
}


   /*UYGULAMA_2*/

  void degeri_artir(int *p) {
    if (p != NULL) {
        *p += 10;
    }
}

  int main(void) {
    int deger = 25;
    degeri_artir(&deger);
    printf("Yeni deger: %d\n", deger); // 35
    return 0;
}




  /*UYGULAM_3*/

 // Mevcut yapýda tüm alanlar 4 bayt olduðu için sizeof(SensorSample)ile alanlarýn toplamý eþit (24==24)çýktý.
 // Ancak yappýya örneðin 1 baytlýk bir uint8_t sensor_status; alaný eklenseydi, derleyici sonraki 4 baytlýk alanýn bellek hizasýný korumak için araya  bayt padding ekleyecekti;böylece alanlar toplam 25 bayt olurken sizeof(struct) deðeri 28 bayt çýkacaktý.


typedef struct {
    uint32_t timestamp_ms;
    float pressure_pa;
    float altitude_m;
    float accel_x_mps2;
    float accel_y_mps2;
    float accel_z_mps2;
} SensorSample;

  int main(void) {
    SensorSample s = {0, 101325.0f, 15.4f, 0.1f, -0.2f, 9.81f};
    printf("Struct boyutu: %zu\n", sizeof(SensorSample));
    printf("Alanlar toplami: %zu\n",
           sizeof(s.timestamp_ms) + sizeof(s.pressure_pa) + sizeof(s.altitude_m) +
           sizeof(s.accel_x_mps2) + sizeof(s.accel_y_mps2) + sizeof(s.accel_z_mps2));
    return 0;
}


   //UYGULAMA_4

   //Yükseliþ sýrasýnda araya giren tek bir hatalý/gürültülü düþük ölçüm , ardýþýk 3 düþüþ kuralý sayesinde erken apogee tetiklenmesine yol açmýyor.
   //Ýritfa zirveye ulaþtýktan sonra arka arkaya 3 ölçüm boyunca düþtüðünde apogee onaylanýyor ve o ana kadarki en yüksek deðerin indeksi (5, 82.5 m) döndürülüyor.

typedef struct {
    float altitude_m;
} AltitudeSample;

// Ardýþýk 3 düþüþ görüldüðünde o ana kadarki en yüksek noktanýn indeksini döndürür
int apogee_tespit_et(const AltitudeSample *data, size_t n) {
    if (data == NULL || n == 0) return -1;

    size_t max_idx = 0;
    int ardIsik_dusus = 0;

    for (size_t i = 1; i < n; i++) {
        if (data[i].altitude_m > data[max_idx].altitude_m) {
            max_idx = i;
            ardIsik_dusus = 0;
        } else if (data[i].altitude_m < data[i - 1].altitude_m) {
            ardIsik_dusus++;
            if (ardIsik_dusus >= 3) {
                return (int)max_idx;
            }
        } else {
            ardIsik_dusus = 0;
        }
    }
    return (int)max_idx;
}

int main(void) {
    AltitudeSample flight[] = {
        {10.0f}, {25.0f}, {18.0f}, // yükseliþte tek gürültülü düþüþ
        {45.0f}, {70.0f}, {82.5f}, // gerçek zirveye yaklaþým/zirve
        {80.0f}, {76.2f}, {71.0f}, {64.5f} // ardýþýk düþüþ
    };
    size_t len = sizeof(flight) / sizeof(flight[0]);
    int idx = apogee_tespit_et(flight, len);
    printf("Tespit edilen apogee indeksi: %d (irtifa: %.1f m)\n", idx, flight[idx].altitude_m);
    return 0;
}

