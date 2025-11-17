#pragma once
#include <stdlib.h>

// Узел для хранения одной цифры
typedef struct Node {
    unsigned char digit;
    struct Node* next;
    struct Node* prev;
} Node;

// Большое целое число
typedef struct {
    Node* head;    // Младший разряд
    Node* tail;    // Старший разряд
    int sign;      // Знак: 1 или -1
} BigInt;

// Арифметические операции
BigInt* bigint_add(BigInt* a, BigInt* b);
BigInt* bigint_sub(BigInt* a, BigInt* b);
BigInt* bigint_mul(BigInt* a, BigInt* b);
BigInt* bigint_div(BigInt* a, BigInt* b);
BigInt* bigint_pow(BigInt* base, int exp);
