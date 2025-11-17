#include "bigInt_utils.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Создать пустое число (0)
BigInt* bigint_new(void) {
    BigInt* num = (BigInt*)malloc(sizeof(BigInt));
    
    Node* node = (Node*)malloc(sizeof(Node));
    node->digit = 0;
    node->next = NULL;
    node->prev = NULL;
    
    num->head = node;
    num->tail = node;
    num->sign = 1;
    
    return num;
}

// Удалить число
void bigint_free(BigInt* num) {
    if (!num) return;
    
    Node* current = num->head;
    while (current) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    free(num);
}

// Копировать число
BigInt* bigint_copy(BigInt* num) {
    BigInt* copy = (BigInt*)malloc(sizeof(BigInt));
    copy->sign = num->sign;
    copy->head = NULL;
    copy->tail = NULL;
    
    Node* current = num->head;
    while (current) {
        bigint_add_digit(copy, current->digit);
        current = current->next;
    }
    
    return copy;
}

// Добавить цифру в конец
void bigint_add_digit(BigInt* num, unsigned char digit) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->digit = digit;
    node->next = NULL;
    node->prev = num->tail;
    
    if (num->tail) {
        num->tail->next = node;
    } else {
        num->head = node;
    }
    num->tail = node;
}

// Убрать ведущие нули
void bigint_remove_zeros(BigInt* num) {
    while (num->tail && num->tail->digit == 0 && num->tail != num->head) {
        Node* temp = num->tail;
        num->tail = num->tail->prev;
        num->tail->next = NULL;
        free(temp);
    }
}

// Сравнить абсолютные значения
int bigint_compare_abs(BigInt* a, BigInt* b) {
    // Подсчитать разряды
    int len_a = 0, len_b = 0;
    Node* node = a->head;
    while (node) { len_a++; node = node->next; }
    node = b->head;
    while (node) { len_b++; node = node->next; }
    
    if (len_a != len_b) {
        return (len_a > len_b) ? 1 : -1;
    }
    
    // Сравнить с старших разрядов
    Node* node_a = a->tail;
    Node* node_b = b->tail;
    
    while (node_a) {
        if (node_a->digit > node_b->digit) return 1;
        if (node_a->digit < node_b->digit) return -1;
        node_a = node_a->prev;
        node_b = node_b->prev;
    }
    
    return 0;
}

// Создать число из строки
BigInt* bigint_from_string(const char* str) {
    if (!str || *str == '\0') {
        return bigint_new();
    }
    
    BigInt* num = (BigInt*)malloc(sizeof(BigInt));
    num->sign = 1;
    num->head = NULL;
    num->tail = NULL;
    
    if (*str == '-') {
        num->sign = -1;
        str++;
    }
    
    while (*str == '0' && *(str + 1) != '\0') {
        str++;
    }
    
    int len = strlen(str);
    for (int i = len - 1; i >= 0; i--) {
        if (isdigit(str[i])) {
            bigint_add_digit(num, str[i] - '0');
        }
    }
    
    if (!num->head) {
        bigint_add_digit(num, 0);
    }
    
    return num;
}

// Создать число из long long
BigInt* bigint_from_int(long long n) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%lld", n);
    return bigint_from_string(buffer);
}

// Преобразовать в строку
char* bigint_to_string(BigInt* num) {
    if (!num || !num->head) {
        char* str = (char*)malloc(2);
        strcpy(str, "0");
        return str;
    }
    
    int len = 0;
    Node* node = num->head;
    while (node) {
        len++;
        node = node->next;
    }
    
    char* str = (char*)malloc(len + 2);
    int pos = 0;
    
    if (num->sign < 0) {
        str[pos++] = '-';
    }
    
    node = num->tail;
    while (node) {
        str[pos++] = '0' + node->digit;
        node = node->prev;
    }
    
    str[pos] = '\0';
    return str;
}

// Сложение положительных чисел
BigInt* bigint_add_positive(BigInt* a, BigInt* b) {
    BigInt* result = (BigInt*)malloc(sizeof(BigInt));
    result->sign = 1;
    result->head = NULL;
    result->tail = NULL;
    
    Node* node_a = a->head;
    Node* node_b = b->head;
    int carry = 0;
    
    while (node_a || node_b || carry) {
        int digit_a = node_a ? node_a->digit : 0;
        int digit_b = node_b ? node_b->digit : 0;
        int sum = digit_a + digit_b + carry;
        
        bigint_add_digit(result, sum % 10);
        carry = sum / 10;
        
        if (node_a) node_a = node_a->next;
        if (node_b) node_b = node_b->next;
    }
    
    return result;
}

// Вычитание положительных чисел (a >= b)
BigInt* bigint_sub_positive(BigInt* a, BigInt* b) {
    BigInt* result = (BigInt*)malloc(sizeof(BigInt));
    result->sign = 1;
    result->head = NULL;
    result->tail = NULL;
    
    Node* node_a = a->head;
    Node* node_b = b->head;
    int borrow = 0;
    
    while (node_a) {
        int digit_a = node_a->digit;
        int digit_b = node_b ? node_b->digit : 0;
        int diff = digit_a - digit_b - borrow;
        
        if (diff < 0) {
            diff += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }
        
        bigint_add_digit(result, diff);
        
        node_a = node_a->next;
        if (node_b) node_b = node_b->next;
    }
    
    bigint_remove_zeros(result);
    return result;
}

