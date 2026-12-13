#include <stdio.h>

int main(void)
{
    const int x = 5;   // x sabit, değeri 5
    x = 10;            // HATA: sabite yeni değer atamaya çalışıyoruz
    printf("%d\n", x);
    return 0;
}
//Derlemeye çalışınca (gcc const_hata.c -o const_hata) program derlenmez ve şuna benzer bir hata verir: const_hata.c: In function 'main':const_hata.c:6:7: error: assignment of read-only variable 'x'
