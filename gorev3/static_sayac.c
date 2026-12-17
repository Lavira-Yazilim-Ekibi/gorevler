#include <stdio.h>

// Kaç kez çağrıldığını sayan fonksiyon
void count_calls(void)
{
    // static: Bu değişken program boyunca yaşar.
    // "= 0" ataması yalnızca BİR KEZ, program başlarken yapılır.
    // Fonksiyon her çağrıldığında tekrar 0 olmaz.
    static int counter = 0;

    counter++;   // her çağrıda 1 artır

    printf("Fonksiyon %d. kez cagrildi\n", counter);
}

int main(void)
{
    count_calls();   // 1. çağrı
    count_calls();   // 2. çağrı
    count_calls();   // 3. çağrı
    return 0;
}
// çıktı: 1., 2. ve 3. kez çağrıldı mesajları. static olmasaydı her seferinde “1. kez” yazardı
