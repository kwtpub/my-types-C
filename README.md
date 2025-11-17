# Большие числа в C

Реализация больших целых чисел произвольной длины через двусвязный список.

## Структура данных

```c
typedef struct Node {
    unsigned char digit;    // Одна цифра (0-9)
    struct Node* next;      // Следующая цифра
    struct Node* prev;      // Предыдущая цифра
} Node;

typedef struct {
    Node* head;    // Младший разряд
    Node* tail;    // Старший разряд
    int sign;      // Знак: 1 или -1
} BigInt;
```

## Как хранится число

Число **12345**:
```
[5] ←→ [4] ←→ [3] ←→ [2] ←→ [1]
 ↑                           ↑
head                       tail
```

## 5 основных операций

### bigInt.h — Публичный интерфейс
```c
BigInt* bigint_add(BigInt* a, BigInt* b);  // Сложение
BigInt* bigint_sub(BigInt* a, BigInt* b);  // Вычитание
BigInt* bigint_mul(BigInt* a, BigInt* b);  // Умножение
BigInt* bigint_div(BigInt* a, BigInt* b);  // Деление
BigInt* bigint_pow(BigInt* base, int exp); // Возведение в степень
```

### bigInt.c — Реализация операций
- **171 строка** — только 5 операций
- Без лишнего кода
- Простая и понятная логика

## Служебные функции в utils

### utils/bigInt_utils.h — Вспомогательные функции
```c
// Создание и удаление
BigInt* bigint_new(void);
BigInt* bigint_from_string(const char* str);
BigInt* bigint_from_int(long long num);
void bigint_free(BigInt* num);

// Преобразование
char* bigint_to_string(BigInt* num);

// Внутренние функции
BigInt* bigint_copy(BigInt* num);
void bigint_add_digit(BigInt* num, unsigned char digit);
void bigint_remove_zeros(BigInt* num);
int bigint_compare_abs(BigInt* a, BigInt* b);
BigInt* bigint_add_positive(BigInt* a, BigInt* b);
BigInt* bigint_sub_positive(BigInt* a, BigInt* b);
```

### utils/bigInt_utils.c — Реализация
- **234 строки** — вся вспомогательная логика
- Создание чисел
- Работа со строками
- Базовые операции

## Пример использования

```c
#include "types/bigInt/bigInt.h"
#include "types/bigInt/utils/bigInt_utils.h"

BigInt* a = bigint_from_string("12345");
BigInt* b = bigint_from_string("6789");

// 5 основных операций
BigInt* sum = bigint_add(a, b);   // 19134
BigInt* diff = bigint_sub(a, b);  // 5556
BigInt* prod = bigint_mul(a, b);  // 83810205
BigInt* quot = bigint_div(a, b);  // 1
BigInt* pow2 = bigint_pow(a, 2);  // 152399025

char* result = bigint_to_string(sum);
printf("%s\n", result);

free(result);
bigint_free(a);
bigint_free(b);
bigint_free(sum);
```

## Структура проекта

```
src/types/bigInt/
├── bigInt.h              (23 строки)  - 5 операций
├── bigInt.c              (171 строка) - Реализация операций
└── utils/
    ├── bigInt_utils.h    (22 строки)  - Вспомогательные функции
    └── bigInt_utils.c    (234 строки) - Реализация utils
```

**Всего:** 450 строк

## Компиляция и запуск

```bash
make          # Компиляция
make run      # Запуск
make clean    # Очистка
```

## Результаты

```
=== Тест операций ===

a = 12345
b = 6789

a + b = 19134
a - b = 5556
a * b = 83810205
a / b = 1
a ^ 2 = 152399025

=== Степени двоек ===

2^64  = 18446744073709551616
2^100 = 1267650600228229401496703205376
2^256 = 115792089237316195423570985008687907853269984665640564039457584007913129639936

Время: 0.001 сек
```

## Алгоритмы

- **Сложение:** Поразрядно с переносом
- **Вычитание:** Через сложение с отрицательным числом
- **Умножение:** "Столбиком" с накоплением
- **Деление:** "Столбиком" с остатком
- **Степень:** Последовательное умножение

## Важно!

Всегда освобождайте память:
```c
BigInt* num = bigint_from_int(42);
// работа с числом
bigint_free(num);  // ← обязательно!
```
