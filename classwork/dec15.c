#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NULL_ELEMENT 1
#define ALLOC_ERROR 2
#define RANGE_ERROR 3

typedef struct ListNode {
    void * data;
    struct ListNode * next_ptr;
} ListNode;

typedef struct U_list {
    ListNode * first_node;
    void (*destructor) (void*);
    size_t element_size;
    size_t size;
} U_list;

U_list u_list_init(void (*dest) (void*), size_t el_size) {
    U_list a;
    a.first_node = NULL;
    a.destructor = dest;
    a.element_size = el_size;
    a.size = 0;
    return a;
}

int u_list_insert(U_list * ptr, const void * element, size_t i) {
    if (ptr == NULL || element == NULL) return NULL_ELEMENT;
    if (i > ptr->size) return RANGE_ERROR;
    ListNode * a = malloc(sizeof(ListNode));
    if (a == NULL) return ALLOC_ERROR;

    a->data = malloc(ptr->element_size);
    if (a->data == NULL) {free(a); return ALLOC_ERROR;}

    memcpy(a->data, element, ptr->element_size);
    
    if (i == 0) {
        ListNode * b = ptr->first_node;
        ptr->first_node = a;
        a->next_ptr = b;
    }
    else {
        size_t j = 1;
        ListNode * node = ptr->first_node;
        while (j != i) {
            j++;
            node = node->next_ptr;
        }
        ListNode * b = node->next_ptr;
        node->next_ptr = a;
        a->next_ptr = b;
    }
    ptr->size++;
    return 0;
}

void destructor(void * a) {
    free(a);
}

void print_voidint(void * p) {
    printf("%d ", *((int *)p));
}

int list_traverse(U_list * ptr, void (*f)(void *)) {
    if (ptr == NULL || ptr->first_node == NULL) return NULL_ELEMENT;
    ListNode * p = ptr->first_node;
    while (p != NULL) {
        f(p->data);
        p = p->next_ptr;
    }
    return 0;
}

int main() {
    U_list a = u_list_init(destructor, sizeof(int));

    for (int i = 0; i < 10; i++) {
        u_list_insert(&a, &i, 0);
    }
    list_traverse(&a, print_voidint);
    return 0;
}