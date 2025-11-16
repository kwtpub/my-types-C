#pragma once 

typedef struct {
  int sign;
  unsigned long long int_part;
  unsigned long long fract_part;
  int accurancy;
} bigFixedInt;

bigFixedInt bigfixedint_add(bigFixedInt* a, bigFixedInt* b); // сложение 
bigFixedInt bigfixedint_sub(bigFixedInt* a, bigFixedInt* b); // вычитание 
bigFixedInt bigfixedint_mul(bigFixedInt a, bigFixedInt b); // умножение 
bigFixedInt bigfixedint_pow(bigFixedInt a, int b); // возведение в степень
bigFixedInt bigfixedint_div(bigFixedInt a, bigFixedInt b); // деление
char* bigfixedint_print(bigFixedInt a); // строковое представление числа

