#include <stdio.h>
#include <stdint.h>

typedef struct {
    uint32_t timestamp_ms;
    double pressure_pa;
    float altitude_m;
    float accel_x_ms2;
    float accel_y_ms2;
    float accel_z_ms2;
} SensorData;

int apogee_basit(const SensorData *veriler, int uzunluk) {
    for (int i = 1; i < uzunluk; i++) {
        if (veriler[i].altitude_m < veriler[i - 1].altitude_m) {
            return i - 1;
        }
    }
    return -1;
}

int apogee_filtreli(const SensorData *veriler, int uzunluk) {
    int dusus_sayaci = 0;
    for (int i = 1; i < uzunluk; i++) {
        if (veriler[i].altitude_m < veriler[i - 1].altitude_m) {
            dusus_sayaci++;
            if (dusus_sayaci == 3) {
                return i - 3;
            }
        } else {
            dusus_sayaci = 0;
        }
    }
    return -1;
}

int main(void) {
    SensorData ucus[] = {
        {   0, 101325.0,   0.0f, 0.0f, 0.0f,  9.81f},
        { 100,  99900.0, 120.0f, 0.1f, 0.0f, 45.20f},
        { 200,  98200.0, 260.0f, 0.2f, 0.1f, 38.50f},
        { 300,  96500.0, 410.0f, 0.1f, 0.1f, 30.10f},
        { 400,  96850.0, 380.0f, 0.0f, 0.2f, 25.00f}, // Gurultulu dusuk olcum
        { 500,  94900.0, 550.0f, 0.1f, 0.0f, 18.40f},
        { 600,  93300.0, 690.0f, 0.0f, 0.1f, 10.20f},
        { 700,  91950.0, 810.0f, 0.1f, 0.0f,  3.10f},
        { 800,  90950.0, 900.0f, 0.0f, 0.0f, -2.50f}, // Gercek tepe noktasi
        { 900,  91040.0, 892.0f, 0.0f, 0.1f, -6.80f},
        {1000,  91230.0, 875.0f, 0.1f, 0.0f, -8.90f},
        {1100,  91500.0, 850.0f, 0.0f, 0.0f, -9.50f}
    };

    int n = sizeof(ucus) / sizeof(ucus[0]);
    int idx_basit = apogee_basit(ucus, n);
    int idx_filtreli = apogee_filtreli(ucus, n);

    printf("Basit tespit    -> Indeks: %d, Irtifa: %.1f m\n", idx_basit, ucus[idx_basit].altitude_m);
    printf("Filtreli tespit -> Indeks: %d, Irtifa: %.1f m\n", idx_filtreli, ucus[idx_filtreli].altitude_m);

    return 0;
}
