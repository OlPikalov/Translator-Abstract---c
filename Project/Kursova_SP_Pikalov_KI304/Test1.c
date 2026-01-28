#include <stdio.h>
#include <locale.h>
#include <stdlib.h> 
#include <stdint.h>
typedef float REAL32;
typedef int16_t INT_16T;

int main() 
{
    setlocale(LC_ALL, "");
  INT_16T A;
   printf("Enter A:");

   scanf("%d",& A);

    while(A >= 0)   {
  A = (A - 1);

   printf("%d\n", A);
   }

    printf("\n");
    return 0;
}
