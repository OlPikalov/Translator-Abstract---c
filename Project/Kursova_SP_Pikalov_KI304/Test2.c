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
  REAL32 AR[5], ORR[2];
  A = 1;
  AR[A] = 10;
  AR[2] = (AR[1] * 2);
   printf("Enter ORR[1]:");

   scanf("%f",& ORR[1]);

   printf(" AR[2]=");

   printf("%f\n", AR[2]);

   printf(" ORR[1]=");

   printf("%f\n", ORR[1]);

    if (AR[2] >= ORR[1])
    {   {

   printf(" AR[2] GE ORR[1]");
   }

    }
    else {

   printf(" AR[2] LE ORR[1]");

    }
    printf("\n");
    return 0;
}
