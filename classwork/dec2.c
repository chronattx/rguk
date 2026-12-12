#include <stdio.h>
#include <stdlib.h>

int replace_all(char * str, char ** new_str, char * from, char * to) {
    char * ptr1 = from;
    size_t len_from = 0;
    while (*ptr1 != '\0') {
        len_from++;
        ptr1++;
    }

    ptr1 = to;
    size_t len_to = 0;
    while (*ptr1 != '\0') {
        len_to++;
        ptr1++;
    }

    ptr1 = str;
    size_t len_str = 0, count_from = 0, i = 0;
    while (*ptr1 != '\0') {
        len_str++;
        if (*ptr1 == from[i]) {
            i++;
            if (i == len_from) {
                count_from++;
                i = 0;
            }
        } 
        else if (i != 0) i = 0;
        ptr1++;
    }

    size_t len_new = len_str - len_from * count_from + len_to * count_from + 1;

    *new_str = malloc(len_new);
    if (*new_str == NULL) return 1;

    *new_str[len_new - 1] = '\0';
    ptr1 = str;
    char * ptr2 = *new_str;
    i = 0;
    char flag = 0;

    while (*ptr2 != '\0') {
        if (*ptr1 == from[i]) {
            flag = 1;
            i++;
            ptr1++;
            if (i == len_from) {
                i = 0;
            }
        }
        else if (flag == 0) {
            *ptr2 = *ptr1;
            ptr1++;
            ptr2++;
        }
        else {

        }
    }

}

typedef struct ListNod {
    int data;
    struct ListNod * next_ptr;
} ListNod;

int append(ListNod * head, int data) {
    if (head == NULL) return 1;
    ListNod * p = head;
    while (p->next_ptr != NULL) {
        p = p->next_ptr;
    }
    ListNod * a = malloc(sizeof(ListNod));
    if (a == NULL) return 1;
    a->data = data;
    a->next_ptr = NULL;
    p->next_ptr = a;
    return 0;
}

int list_remove(ListNod ** head) {
    if (*head == NULL) return 1;
    ListNod * p = *head;
    if (p->next_ptr == NULL) {
        free(p);
        *head = NULL;
    }
    while (p->next_ptr->next_ptr != NULL) {
        p = p->next_ptr;
    }
    free(p->next_ptr);
    p->next_ptr = NULL;
    return 0;
}

int list_print(ListNod * head) {
    
    ListNod * nod_ptr = head;
    if (nod_ptr == NULL) {
        return 1;
    }
    printf("[");
    while (nod_ptr->next_ptr != NULL) {
        printf("%d, ", nod_ptr->data);
        nod_ptr = nod_ptr->next_ptr;
    }
    printf("%d]\n", nod_ptr->data);
    return 0;
}

int list_kappend(ListNod * head, int data, size_t k) {
    if (head == NULL) return 1;
    ListNod * p = head;
    for (size_t i = 0; i < k; i++) {
        if (p->next_ptr == NULL) return 1;
        p = p->next_ptr;
    }
    ListNod * a = malloc(sizeof(ListNod));
    if (a == NULL) return 1;
    a->data = data;
    a->next_ptr = p->next_ptr;
    p->next_ptr = a;
    return 0;
}

int list_kremove(ListNod ** head, size_t k) {
    if (*head == NULL) return 1;
    ListNod * p = *head;
    if (p->next_ptr == NULL) {
        if (k != 0) return 1;
        free(p);
        *head = NULL;
    }
    for (size_t i = 1; i < k; i++) {
        if (p->next_ptr->next_ptr == NULL) return 1;
        p = p->next_ptr;
    }
    ListNod * np = p->next_ptr->next_ptr;
    free(p->next_ptr);
    p->next_ptr = np;
    return 0;
}

int list_traverse(ListNod * head, int (*f)(int)) {
    if (head == NULL) return 1;
    ListNod * p = head;
    while (p != NULL) {
        p->data = f(p->data);
        p = p->next_ptr;
    }
    return 0;
}

int plus3(int a) {return a + 3;}
int minus7(int a) {return a - 7;}
int isneg(int a) {
    if (a < 0) return 1;
    return 0;
}

int main() {
    ListNod a = {0, NULL};
    ListNod * head = &a;
    append(head, 1);
    append(head, 2);
    append(head, 3);
    append(head, 4);
    append(head, 5);
    append(head, 6);
    append(head, 7);
    append(head, 8);
    append(head, 9);
    append(head, 10);
    append(head, 11);
    list_print(head);
    // list_kremove(&head, 5);
    // list_print(head);
    // list_kremove(&head, 2);
    // list_print(head);
    // list_kappend(head, 22, 6);
    // list_print(head);
    // list_kappend(head, 92, 6);
    // list_print(head);
    list_traverse(head, plus3);
    list_print(head);
    list_traverse(head, minus7);
    list_print(head);
    list_traverse(head, isneg);
    list_print(head);
    return 0;
}