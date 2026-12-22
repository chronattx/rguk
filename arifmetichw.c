#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OK 0
#define ZERO_ERROR 1
#define SKOBKI_ERROR 2
#define ALLOC_ERROR 3
#define EMPTY 4
#define TOO_LONG 5
#define ILLEGAL_CHAR 6

#define INFIX_LEN 100
#define POSTFIX_LEN 200

void flush_line() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

typedef struct {
    int *  data;
    size_t size;
    size_t capacity;
} IntStack;

typedef struct {
    char * data;
    size_t size;
    size_t capacity;
} CharStack;

int int_stack_init(IntStack * s) {

    s ->     size = 0;
    s -> capacity = 2;
    s ->     data = (int *) malloc(2 * sizeof(int));

    if (s -> data == NULL) return ALLOC_ERROR;
    return OK;
}

int char_stack_init(CharStack * s) {
    s ->     size = 0;
    s -> capacity = 2;
    s ->     data = (char *) malloc(2);

    if (s -> data == NULL) return ALLOC_ERROR;
    return OK;
}

int int_push(IntStack * s, int value) {
    if (s->capacity == s->size) {

        size_t new_capacity = s->capacity * 2;
        int * tmp = realloc(s->data, new_capacity * sizeof(int));
        if (tmp == NULL) return ALLOC_ERROR;

        s ->     data = tmp;
        s -> capacity = new_capacity;
    }
    s->data[s->size] = value;
    s->size++;
    return OK;
}

int int_pop(IntStack * s, int * dest) {
    if (s->size == 0) return EMPTY;
    *dest = s->data[s->size - 1];
    s->size--;
    return OK;
}

int char_push(CharStack * s, char value) {
    if (s->capacity == s->size) {

        size_t new_capacity = s->capacity * 2;
        char * tmp = realloc(s->data, new_capacity);
        if (tmp == NULL) return ALLOC_ERROR;

        s ->     data = tmp;
        s -> capacity = new_capacity;
    }
    s->data[s->size] = value;
    s->size++;
    return 1;
}

int char_pop(CharStack * s, char * dest) {
    if (s->size == 0) return EMPTY;
    *dest = s->data[s->size - 1];
    s->size--;
    return OK;
}

int get_infix(char infix[INFIX_LEN]) {
    int c;
    size_t i = 0;
    while ((c = getchar()) != EOF && c != '\n' && c != '\0') {
        if (i == INFIX_LEN - 1) {
            flush_line();
            return TOO_LONG;
        }
        infix[i] = (char) c;
        i++;
    }
    infix[i] = '\0';
    return OK;
}

int check_skobki(char infix[INFIX_LEN]) {
    size_t counter = 0, i = 0;
    while (infix[i] != '\0') {
        if (infix[i] == '(') counter++;
        else if (infix[i] == ')') counter--;
        if (counter < 0) return SKOBKI_ERROR;
        i++;
    }
    if (counter != 0) return SKOBKI_ERROR;
    return OK;
}

int is_operator(char c) {
    switch (c)
    {
    case '-':
        return 1;
    case '+':
        return 1;
    case '*':
        return 1;
    case '/':
        return 1;
    case '^':
        return 1;
    case '%':
        return 1;
    default:
        return 0;
    }
}

int is_digit(char c) {
    if ('0' <= c <= '9') return 1;
    return 0;
}

int precedence(char op1, char op2) {
    int i1, i2;
    switch (op1)
    {
    case '+':
        
        break;
    
    default:
        break;
    }
}

int get_postfix(char * infix, char * postfix) {
    char * iptr = infix;
    char * pptr = postfix;
    CharStack stack;
    int result = char_stack_init(&stack);
    if (result == ALLOC_ERROR) return ALLOC_ERROR;

    char_push(&stack, '(');

    while (*iptr != '\0') {
        if (*iptr == '(') {
            char_push(&stack, *iptr);
        }
        else if (is_digit(*iptr)) {
            *pptr = *iptr;
            pptr++;
        }
        else if (*iptr == ')') {

        }
        else if (is_operator(*iptr)) {

        }
        iptr++;
    }
}

int calc_cycle() {
    int playing = 1;
    while (playing == 1) {
        printf("enter an infix expression: ");
        char infix[INFIX_LEN];

        int result = get_infix(infix);
        if (result == TOO_LONG) {
            printf("too long\n");
            continue;
        }

        result = check_skobki(infix);
        if (result == SKOBKI_ERROR) {
            printf("wrong skobki\n");
            continue;
        }

        char postfix[POSTFIX_LEN];
        result = get_postfix(infix, postfix);
    }
    return OK;
}

int main() {
    calc_cycle();
    return 0;
}