#include <stdio.h>

void degerleDegistir(int x) {
    x = 50;
}

void pointerlaDegistir(int *x) {
    *x = 50;
}

int main(void) {
    int deger = 10;
    printf("Baslangic: %d (Adres: %p)\n", deger, (void*)&deger);

    degerleDegistir(deger);
    printf("Pointer olmadan: %d\n", deger);

    pointerlaDegistir(&deger);
    printf("Pointer ile:     %d\n", deger);

    return 0;
}
