#pragma once 
#include "../bigFixedInt.h"



void normalize(bigFixedInt* a, bigFixedInt* b); // нормализация чисел после запятой для правильных расчетов 

unsigned long long to_int(const bigFixedInt* a);
    // unsigned long long base = 1;
    // for (int i = 0; i < a->accurancy; i++) base *= 10;
    // return a->int_part * base + a->fract_part;

bigFixedInt from_int(unsigned long long value, int scale, int sign); // из int в bigFixedInt;

