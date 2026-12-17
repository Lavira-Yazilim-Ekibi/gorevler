#include <stdio.h>
#include <stdint.h>

// Sadece bu .c dosyasi icinden cagrilabilen static fonksiyon
static void cagri_sayaci(void) {
    static uint32_t sayac = 0; // Program bitene kadar degerini RAM'de korur
    sayac++;
    printf("Fonksiyon %u. kez cagrildi.\n", sayac);
}

int main(void) {
    cagri_sayaci();
    cagri_sayaci();
    cagri_sayaci();

    const int max_irtifa = 3000;
    printf("Sabit deger: %d\n", max_irtifa);

    // max_irtifa = 3500; // Derleme hatasi verdigi icin yoruma alindi

    return 0;
}
