#include "bigFixedInt_unils.h"


void normalize(bigFixedInt* a, bigFixedInt* b) 
{
  if(a->accurancy == b->accurancy) return; 

  if(a->accurancy < b->accurancy) {
    int diff = b->accurancy - a->accurancy;
    while (diff > 0) {
      a->fract_part *= 10;
      diff--;
    };
  };

  if(b->accurancy < a->accurancy) {
    int diff = a->accurancy - b->accurancy;
    while (diff > 0) {
      b->fract_part *= 10;
      diff--;
    };
  };
};

unsigned long long to_int(const bigFixedInt* a) {
    unsigned long long base = 1;
    for (int i = 0; i < a->accurancy; i++) base *= 10;
    return a->int_part * base + a->fract_part;
}

bigFixedInt from_int(unsigned long long value, int accurancy, int sign) {
    bigFixedInt r;
    r.sign = sign;
    r.accurancy = accurancy;

    unsigned long long base = 1;
    for (int i = 0; i < accurancy; i++) base *= 10;

    r.int_part = value / base;
    r.fract_part = value % base;

    return r;
}



