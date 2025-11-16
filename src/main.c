#include <stdio.h>
#include <locale.h>
#include "types/bigFixedInt/bigFixedInt.h"

int main(void) 
{
    setlocale(LC_ALL, "");

    bigFixedInt a = (bigFixedInt){1, 12, 340, 3};  // 12.340
    bigFixedInt b = (bigFixedInt){1, 3, 200, 3};   // 3.200

    bigFixedInt sum  = bigfixedint_add(&a, &b);
    bigFixedInt diff = bigfixedint_sub(&a, &b);
    bigFixedInt prod = bigfixedint_mul(a, b);
    bigFixedInt quot = bigfixedint_div(a, b);
    bigFixedInt pow2 = bigfixedint_pow(a, 2);

    printf("a      = %s\n", bigfixedint_print(a));
    printf("b      = %s\n", bigfixedint_print(b));
    printf("a + b  = %s\n", bigfixedint_print(sum));
    printf("a - b  = %s\n", bigfixedint_print(diff));
    printf("a * b  = %s\n", bigfixedint_print(prod));
    printf("a / b  = %s\n", bigfixedint_print(quot));
    printf("a ^ 2  = %s\n", bigfixedint_print(pow2));

    return 0;
}

