#include <stdio.h>
#include <stdint.h>

void printbinary(uint8_t reg){
printf("Binary: 0b");
for(int i=7;i>=0;i--){
    //her biti maskeleyip ekrana basıyoruz.
    int bit=(reg>>i)&1;
    printf("%d",bit);
}
printf("(Hex:0x%02X)\n",reg);
}

//Bit Set(1 yapma)
uint8_t bitSet(uint8_t reg,uint8_t bit_pos){

return reg | (1<< bit_pos);

}

//Bit Clear(0 yapma)
uint8_t bitClear(uint8_t reg,uint8_t bit_pos)
{
    return reg&~(1<<bit_pos);
}

//Bit Toggle(tersleme)

uint8_t bitToggle(uint8_t reg,uint8_t bit_pos)
{
    return reg^(1<<bit_pos);
}

//Bit Read(okuma)
uint8_t bitRead(uint8_t reg,uint8_t bit_pos)
{
    return (reg>> bit_pos)&1;
}



int main()
{

  uint8_t my_register=0x00;//başlangıçta hepsi sıfır

  printf("----BASLANGIC-----\n");

    printbinary(my_register);

    //3. biti set etme
    my_register=bitSet(my_register,3);
    printf("\n3. bit set edildikten sonra:\n");
    printbinary(my_register);

    //3. bitin durumunu okuma
    printf("\n3. bitin degeri:%d\n",bitRead(my_register,3));

    //3. biti toggle etme(0 yap)
    my_register=bitToggle(my_register,3);
    printf("\n3. bit toggle edildikten sonra:\n");
    printbinary(my_register);

    return 0;

}















