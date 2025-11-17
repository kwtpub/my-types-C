#include "bigInt.h"
#include "utils/bigInt_utils.h"

// Сложение
BigInt* bigint_add(BigInt* a, BigInt* b) {
    BigInt* result;
    
    if (a->sign == b->sign) {
        result = bigint_add_positive(a, b);
        result->sign = a->sign;
    } else {
        int cmp = bigint_compare_abs(a, b);
        
        if (cmp >= 0) {
            result = bigint_sub_positive(a, b);
            result->sign = a->sign;
        } else {
            result = bigint_sub_positive(b, a);
            result->sign = b->sign;
        }
    }
    
    return result;
}

// Вычитание
BigInt* bigint_sub(BigInt* a, BigInt* b) {
    BigInt* b_copy = bigint_copy(b);
    b_copy->sign *= -1;
    
    BigInt* result = bigint_add(a, b_copy);
    bigint_free(b_copy);
    
    return result;
}

// Умножение
BigInt* bigint_mul(BigInt* a, BigInt* b) {
    BigInt* result = bigint_from_int(0);
    
    Node* node_b = b->head;
    int position = 0;
    
    while (node_b) {
        BigInt* partial = (BigInt*)malloc(sizeof(BigInt));
        partial->sign = 1;
        partial->head = NULL;
        partial->tail = NULL;
        
        // Нули для позиции
        for (int i = 0; i < position; i++) {
            bigint_add_digit(partial, 0);
        }
        
        // Умножение на одну цифру
        Node* node_a = a->head;
        int carry = 0;
        
        while (node_a || carry) {
            int digit_a = node_a ? node_a->digit : 0;
            int product = digit_a * node_b->digit + carry;
            
            bigint_add_digit(partial, product % 10);
            carry = product / 10;
            
            if (node_a) node_a = node_a->next;
        }
        
        BigInt* temp = result;
        result = bigint_add(result, partial);
        bigint_free(temp);
        bigint_free(partial);
        
        node_b = node_b->next;
        position++;
    }
    
    result->sign = a->sign * b->sign;
    return result;
}

// Деление
BigInt* bigint_div(BigInt* a, BigInt* b) {
    // Проверка на ноль
    if (b->head == b->tail && b->head->digit == 0) {
        return bigint_from_int(0);
    }
    
    if (bigint_compare_abs(a, b) < 0) {
        return bigint_from_int(0);
    }
    
    BigInt* result = (BigInt*)malloc(sizeof(BigInt));
    result->sign = 1;
    result->head = NULL;
    result->tail = NULL;
    
    BigInt* remainder = bigint_from_int(0);
    Node* current = a->tail;
    
    while (current) {
        // Добавить цифру к остатку
        Node* new_node = (Node*)malloc(sizeof(Node));
        new_node->digit = current->digit;
        new_node->next = NULL;
        new_node->prev = NULL;
        
        if (remainder->head->digit == 0 && remainder->head == remainder->tail) {
            free(remainder->head);
            remainder->head = new_node;
            remainder->tail = new_node;
        } else {
            new_node->next = remainder->head;
            remainder->head->prev = new_node;
            remainder->head = new_node;
        }
        
        // Считаем сколько раз b входит в remainder
        int count = 0;
        while (bigint_compare_abs(remainder, b) >= 0) {
            BigInt* temp = remainder;
            remainder = bigint_sub(remainder, b);
            bigint_free(temp);
            count++;
        }
        
        // Добавить цифру частного
        Node* res_node = (Node*)malloc(sizeof(Node));
        res_node->digit = count;
        res_node->next = NULL;
        res_node->prev = NULL;
        
        if (!result->head) {
            result->head = res_node;
            result->tail = res_node;
        } else {
            res_node->next = result->head;
            result->head->prev = res_node;
            result->head = res_node;
        }
        
        current = current->prev;
    }
    
    bigint_free(remainder);
    bigint_remove_zeros(result);
    result->sign = a->sign * b->sign;
    
    return result;
}

// Возведение в степень
BigInt* bigint_pow(BigInt* base, int exp) {
    if (exp == 0) {
        return bigint_from_int(1);
    }
    
    if (exp < 0) {
        return bigint_from_int(0);
    }
    
    BigInt* result = bigint_from_int(1);
    
    for (int i = 0; i < exp; i++) {
        BigInt* temp = result;
        result = bigint_mul(result, base);
        bigint_free(temp);
    }
    
    return result;
}
