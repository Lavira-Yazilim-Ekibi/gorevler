#include <stdio.h>
#include <stdint.h>

int main(void) {
    printf("char:      %zu byte\n", sizeof(char));
    printf("short:     %zu byte\n", sizeof(short));
    printf("int:       %zu byte\n", sizeof(int));
    printf("long:      %zu byte\n", sizeof(long));
    printf("long long: %zu byte\n", sizeof(long long));
    printf("float:     %zu byte\n", sizeof(float));
    printf("double:    %zu byte\n\n", sizeof(double));

    uint8_t sayac = 255;
    printf("Baslangic (uint8_t): %u\n", sayac);
    sayac = sayac + 1;
    printf("255 + 1 sonrasi:     %u\n", sayac);

    return 0;
}
