#include <stdio.h>
#include <locale.h>
#include <time.h>
#include "types/bigFixedInt/bigFixedInt.h"
#include "types/bigInt/bigInt.h"
#include "types/bigInt/utils/bigInt_utils.h"

void print_power_of_two_row(int exp) {
    BigInt* base = bigint_from_int(2);
    BigInt* result = bigint_pow(base, exp);
    char* str = bigint_to_string(result);
    
    printf("| %-24d | %-70s |\n", exp, str);
    
    free(str);
    bigint_free(result);
    bigint_free(base);
}

void print_table_header() {
    printf("+");
    for (int i = 0; i < 26; i++) printf("-");
    printf("+");
    for (int i = 0; i < 72; i++) printf("-");
    printf("+\n");
    
    printf("| %-24s | %-70s |\n", "Показатель степени", "Значение числа");
    
    printf("+");
    for (int i = 0; i < 26; i++) printf("-");
    printf("+");
    for (int i = 0; i < 72; i++) printf("-");
    printf("+\n");
}

void print_table_footer() {
    printf("+");
    for (int i = 0; i < 26; i++) printf("-");
    printf("+");
    for (int i = 0; i < 72; i++) printf("-");
    printf("+\n");
}


void test_bigfixed() {
    printf("=== Задание 1: Вещественные числа с фиксированной точкой ===\n\n");
    
    bigFixedInt a = (bigFixedInt){1, 12, 340, 3};  // 12.340
    bigFixedInt b = (bigFixedInt){1, 3, 200, 3};   // 3.200

    printf("Тип данных: struct { int sign; unsigned long long int_part; unsigned long long fract_part; int accurancy; }\n");
    printf("Особенность: Дробные числа с фиксированной точностью\n\n");

    bigFixedInt sum  = bigfixedint_add(a, b);
    bigFixedInt diff = bigfixedint_sub(a, b);
    bigFixedInt prod = bigfixedint_mul(a, b);
    bigFixedInt quot = bigfixedint_div(a, b);
    bigFixedInt pow2 = bigfixedint_pow(a, 2);

    printf("a      = %s\n", bigfixedint_print(a));
    printf("b      = %s\n", bigfixedint_print(b));
    printf("a + b  = %s\n", bigfixedint_print(sum));
    printf("a - b  = %s\n", bigfixedint_print(diff));
    printf("a * b  = %s\n", bigfixedint_print(prod));
    printf("a / b  = %s\n", bigfixedint_print(quot));
    printf("a ^ 2  = %s\n\n", bigfixedint_print(pow2));
}



int main(void) {
    setlocale(LC_ALL, "");
    
    clock_t start = clock();
    
    // Тест первого задания
    test_bigfixed();
    
    // Тест второго задания
    test_bigint();
    
    printf("=== Демонстрация больших чисел ===\n");
    printf("=== Степени двоек ===\n\n");
    
    int powers[] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
        11, 12, 13, 14, 15, 16, 17, 18, 19, 20,
        21, 22, 23, 24, 32, 48, 64
    };
    
    print_table_header();
    for (int i = 0; i < 28; i++) {
        print_power_of_two_row(powers[i]);
    }
    print_table_footer();
    clock_t end = clock();
    double time = (double)(end - start) / CLOCKS_PER_SEC;
    
    printf("\n=== Время выполнения ===\n");
    printf("Время: %.6f сек\n", time);
    
    return 0;
}

