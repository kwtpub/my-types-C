#pragma once
#include "../bigInt.h"

// Создание и удаление
BigInt* bigint_new(void);
BigInt* bigint_from_string(const char* str);
BigInt* bigint_from_int(long long num);
void bigint_free(BigInt* num);

// Преобразование
char* bigint_to_string(BigInt* num);

// Вспомогательные функции
BigInt* bigint_copy(BigInt* num);
void bigint_add_digit(BigInt* num, unsigned char digit);
void bigint_remove_zeros(BigInt* num);
int bigint_compare_abs(BigInt* a, BigInt* b);

// Базовые операции над положительными числами
BigInt* bigint_add_positive(BigInt* a, BigInt* b);
BigInt* bigint_sub_positive(BigInt* a, BigInt* b);

