#include <stdio.h>
#include <stdint.h>

/* Degeri 8 bit ikilik olarak ekrana yazar */
void print_binary(uint8_t value)
{
    for (int i = 7; i >= 0; i--) {          /* 7. bitten 0. bite dogru */
        printf("%d", (value >> i) & 1);     /* i. biti sagA kaydir, oku, yazdir */
    }
    printf("\n");
}

/* Biti 1 yapar */
uint8_t set_bit(uint8_t reg, uint8_t bit)
{
    return reg | (1U << bit);
}

/* Biti 0 yapar */
uint8_t clear_bit(uint8_t reg, uint8_t bit)
{
    return reg & ~(1U << bit);
}

/* Biti tersine cevirir */
uint8_t toggle_bit(uint8_t reg, uint8_t bit)
{
    return reg ^ (1U << bit);
}

/* Biti okur: 0 ya da 1 dondurur */
uint8_t read_bit(uint8_t reg, uint8_t bit)
{
    return (reg >> bit) & 1U;
}

int main(void)
{
    uint8_t reg = 0x00;   /* register gibi kullandigimiz degisken */

    printf("Baslangic       : "); print_binary(reg);

    reg = set_bit(reg, 3);
    printf("set_bit(3)      : "); print_binary(reg);

    reg = set_bit(reg, 5);
    printf("set_bit(5)      : "); print_binary(reg);

    reg = clear_bit(reg, 3);
    printf("clear_bit(3)    : "); print_binary(reg);

    reg = toggle_bit(reg, 0);
    printf("toggle_bit(0)   : "); print_binary(reg);

    reg = toggle_bit(reg, 0);
    printf("toggle_bit(0)   : "); print_binary(reg);

    printf("read_bit(5)     : %d\n", read_bit(reg, 5));
    printf("read_bit(3)     : %d\n", read_bit(reg, 3));

    return 0;
}
