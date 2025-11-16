#include "bigFixedInt.h"
#include <stdio.h>
#include "untils/bigFixedInt_unils.h"


bigFixedInt bigfixedint_add(bigFixedInt *a, bigFixedInt *b) {
    normalize(a, b);

    unsigned long long A = to_int(a);
    unsigned long long B = to_int(b);

    unsigned long long result;

    if (a->sign == b->sign) {
        result = A + B;
        return from_int(result, a->accurancy, a->sign);
    } else {
        if (A >= B) {
            result = A - B;
        } else {
            result = B - A;
            a->sign = b->sign;
        }

        return from_int(result, a->accurancy, a->sign);
    }
};

bigFixedInt bigfixedint_sub(bigFixedInt *a, bigFixedInt *b) {
    b->sign *= -1;
    return bigfixedint_add(a, b);
}

bigFixedInt bigfixedint_mul(bigFixedInt a, bigFixedInt b) {
    unsigned long long A = to_int(&a);
    unsigned long long B = to_int(&b);

    unsigned long long R = A * B;

    return from_int(R, a.accurancy + b.accurancy, a.sign * b.sign);
}

bigFixedInt bigfixedint_div(bigFixedInt a, bigFixedInt b) {
    normalize(&a, &b);

    unsigned long long A = to_int(&a);
    unsigned long long B = to_int(&b);

    bigFixedInt result = {1, 0, 0, a.accurancy};

    if (B == 0) {
        return result;
    }

    unsigned long long base = 1;
    for (int i = 0; i < a.accurancy; i++) {
        base *= 10;
    }

    unsigned long long R = (A * base) / B;

    int sign = (a.sign == b.sign) ? 1 : -1;

    return from_int(R, a.accurancy, sign);
}

bigFixedInt bigfixedint_pow( bigFixedInt a, int n) {
    bigFixedInt result = a;

    for (int i = 1; i < n; i++) {
        result = bigfixedint_mul(result, a);
    }
    return result;
}


char* bigfixedint_print(bigFixedInt a) {
    static char buffer[64];

    if (a.sign < 0) {
        snprintf(buffer, sizeof(buffer), "-%llu.%0*llu", a.int_part, a.accurancy, a.fract_part);
    } else {
        snprintf(buffer, sizeof(buffer), "%llu.%0*llu", a.int_part, a.accurancy, a.fract_part);
    }

    return buffer;
}

