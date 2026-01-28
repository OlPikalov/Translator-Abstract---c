#include <stdio.h>
#include <locale.h>
#include <stdlib.h> 
#include <stdint.h>
typedef float REAL32;
typedef int16_t INT_16T;

int main() 
{
    setlocale(LC_ALL, "");
  INT_16T A, E;
  REAL32 B;
  INT_16T C;
  C = (10 + 2);
  A = (10 * 2);
  B = (10.150 - 1.280);
   printf("Enter A:");

   scanf("%d",& A);

    if (B == A)
    {   {
   }

    }
    if (!(C <= B))
    {   {
  B = 10201.332;

   printf(" B = ");

   printf("%f\n", B);
   }

    }
    if ((C >= B && A != B))
    {   {
  B = (B - A);
   }

    }
    else {
  C = 20;

    }  B = 10;
  C = (42 * 21);
  A = (10 % 2);
  E = (B + C);

   printf(" B =");

   printf("%f\n", B);

   printf(" A =");

   printf("%d\n", A);

   printf(" C =");

   printf("%d\n", C);

   printf(" E =");

   printf("%d\n", E);

    printf("\n");
    return 0;
}
