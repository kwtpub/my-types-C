#pragma once 
#include "../bigFixedInt.h"



void normalize(bigFixedInt* a, bigFixedInt* b); // нормализация чисел после запятой для правильных расчетов 

unsigned long long to_int(const bigFixedInt* a);

bigFixedInt from_int(unsigned long long value, int scale, int sign); // из int в bigFixedInt;

