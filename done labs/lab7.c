#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OK 0
#define ALLOC_ERROR 1
#define INDEX_ERROR 2
#define DIDNTOPEN 3
#define SIZE_ERROR 4
#define INPUT_ERROR 5
#define EMPTY 6

#define WORD_LEN 30
#define STR_LEN 100
#define PATH_LEN 20

// 1 ЗАДАНИЕ

typedef struct ListNode {
    int value;
    struct ListNode * next;
    struct ListNode * prev;
} ListNode;

typedef struct {
    ListNode * head;
    size_t size;
} List;

void list_init(List * ptr) {
    ptr->head = NULL;
    ptr->size = 0;
}

ListNode * node_init(int value) {
    ListNode * ptr;
    if ((ptr = malloc(sizeof(ListNode))) == NULL) return NULL;
    ptr->value = value;
    ptr->next = NULL;
    ptr->prev = NULL;
    return ptr;
}

int list_append(List * ptr, int value) {
    ListNode * new;
    new = node_init(value);
    if (new == NULL) return ALLOC_ERROR;
    if (ptr->size == 0) {
        ptr->head = new;
        new->next = new;
        new->prev = new;
        ptr->size++;
    }
    else {
        ListNode * nodeptr = ptr->head;
        while (nodeptr->next != ptr->head) nodeptr = nodeptr->next;
        nodeptr->next = new;
        ptr->head->prev = new;
        new->next = ptr->head;
        new->prev = nodeptr;
        ptr->size++;
    }
    return OK;
}

void list_destroy(List * ptr) {
    ListNode * nodeptr = ptr->head, * next;
    while (ptr->size != 0) {
        next = nodeptr->next;
        free(nodeptr);
        nodeptr = next;
        ptr->size--;
    }
}

int josephus(int n, int k, int * res) {
    if (k <= 0) return INDEX_ERROR;

    List people = { .head = NULL, .size = 0 };

    for (int x = 0; x < n; x++) {
        if (list_append(&people, x) != OK) {
            list_destroy(&people);
            return ALLOC_ERROR;
        }
    }
    ListNode * nodeptr = people.head, * next, * prev;
    while (people.size > 1) {
        for (int i = 0; i < k - 1; i++) nodeptr = nodeptr->next;
        next = nodeptr->next;
        prev = nodeptr->prev;
        printf("%d ", nodeptr->value);
        free(nodeptr);
        prev->next = next;
        next->prev = prev;
        people.size--;
        nodeptr = next;
    }
    *res = nodeptr->value;
    printf("\n");
    return OK;
}

// 2 ЗАДАНИЕ

void flush_line() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

typedef struct CharlistNode {
    char * value;
    struct CharlistNode * next;
    struct CharlistNode * prev;
} CharlistNode;

typedef struct {
    CharlistNode * head;
    size_t size;
} Charlist;

void charlist_init(Charlist * ptr) {
    ptr->head = NULL;
    ptr->size = 0;
}

CharlistNode * charnode_init(char * value) {
    CharlistNode * ptr = malloc(sizeof(CharlistNode));
    if (ptr == NULL) return NULL;
    ptr->value = malloc(strlen(value) + 1);
    if (ptr->value == NULL) {
        free(ptr);
        return NULL;
    }
    strcpy(ptr->value, value);
    ptr->next = NULL;
    ptr->prev = NULL;
    return ptr;
}

int char_compare(char a, char b) {
    int aa = -1, bb = -1;
    if (a >= 'A' && a <= 'Z') {
        aa = (a - 'A') * 2;
    }
    else if (a >= 'a' && a <= 'z') {
        aa = (a - 'a') * 2 + 1;
    }
    if (b >= 'A' && b <= 'Z') {
        bb = (b - 'A') * 2;
    }
    else if (b >= 'a' && b <= 'z') {
        bb = (b - 'a') * 2 + 1;
    }
    if (aa > bb) return 1;
    if (bb > aa) return -1;
    return 0;
}

int word_compare(char * first, char * second) {    // 1 if >, 0 if =, -1 if <
    for (size_t i = 0; i < WORD_LEN; i++) {
        int f = 0;
        if (first[i] == '\0') f = 1;
        if (second[i] == '\0') f += 2;
        if (f == 1) return -1;
        if (f == 2) return 1;
        if (f == 3) return 0;

        f = char_compare(first[i], second[i]);
        if (f != 0) return f;
    }
    return 0;
}

int find_and_append(Charlist * ptr, char * word) {
    CharlistNode * new = charnode_init(word);
    if (new == NULL) return ALLOC_ERROR;

    if (ptr->head == NULL) {
        ptr->head = new;
        ptr->size++;
        return OK;
    }

    if (word_compare(word, ptr->head->value) == -1) {
        new->next = ptr->head;
        ptr->head->prev = new;
        ptr->head = new;
        ptr->size++;
        return OK;
    }

    CharlistNode * nodeptr = ptr->head;

    while (1) {
        if (nodeptr->next == NULL) {
            nodeptr->next = new;
            new->prev = nodeptr;
            break;
        }
        if (word_compare(word, nodeptr->next->value) < 1) {
            new->next = nodeptr->next;
            nodeptr->next->prev = new;
            new->prev = nodeptr;
            nodeptr->next = new;
            break;
        }
        nodeptr = nodeptr->next;
    }
    ptr->size++;
    return OK;
}

void charlist_destroy(Charlist * ptr) {
    CharlistNode * nodeptr = ptr->head;
    while (nodeptr != NULL) {
        CharlistNode * next = nodeptr->next;
        free(nodeptr->value);
        free(nodeptr);
        nodeptr = next;
    }
    ptr->head = NULL;
    ptr->size = 0;
}

void charlist_print(const Charlist * ptr) {
    if (ptr->head == NULL) {
        printf("(empty)\n");
        return;
    }
    CharlistNode * nodeptr = ptr->head;
    while (nodeptr != NULL) {
        printf("%s", nodeptr->value);
        if (nodeptr->next != NULL) printf(" -> ");
        nodeptr = nodeptr->next;
    }
    printf("\n");
}

int wordlist() {
    Charlist lst;
    charlist_init(&lst);
    while (1) {
        printf("enter a word: ");
        char word[WORD_LEN];
        int c, f = 1;
        size_t i = 0;
        while ((c = getchar()) != '\n' && c != ' ') {
            if (i == WORD_LEN - 1) {
                printf("too long");
                flush_line();
                f = 1;
                break;
            }
            f = 0;
            word[i] = c;
            i++;
        }
        if (f == 1) continue;
        word[i] = '\0';
        find_and_append(&lst, word);
        char a;
        while (1) {
            printf("continue? (y/n) ");
            if (scanf(" %c", &a) != 1) continue;
            if (a == 'y') {
                break;
            }
            if (a == 'n') break;
        }
        if (a == 'n') break;
        flush_line();
    }
    charlist_print(&lst);
    charlist_destroy(&lst);
    return OK;

}

// 3 ЗАДАНИЕ

typedef struct {
    char ** data;
    size_t size;
    size_t capacity;
} Queue;

int queue_init(Queue * q) {
    q->size = 0;
    q->capacity = 1;
    q->data = (char **) malloc(sizeof(char*) * q->capacity);
    if (q->data == NULL) return ALLOC_ERROR;
    return OK;
}

void queue_destroy(Queue * q) {
    for (size_t i = 0; i < q->size; i++) {
        free(q->data[i]);
    }
    free(q->data);
    q->data = NULL;
    q->size = 0;
    q->capacity = 0;
}

int queue_append(Queue * ptr, char * s) {
    if (ptr->capacity == ptr->size) {
        if (ptr->capacity >= SIZE_MAX / 2) return SIZE_ERROR;
        size_t new_cap = ptr->capacity * 2;

        char ** tmp = (char**) realloc(ptr->data, sizeof(char*) * new_cap);
        if (tmp == NULL) return ALLOC_ERROR;

        ptr->data = tmp;
        ptr->capacity = new_cap;
    }
    char * copy = malloc(strlen(s) + 1);
    if (copy == NULL) return ALLOC_ERROR;
    strcpy(copy, s);

    ptr->data[ptr->size] = copy;
    ptr->size++;
    return OK;
}

int writemodk(char * filename1, char * filename2, int k) {
    FILE * fp1 = fopen(filename1, "r");
    if (fp1 == NULL) return DIDNTOPEN;

    FILE * fp2 = fopen(filename2, "w");
    if (fp2 == NULL) {fclose(fp1); return DIDNTOPEN;}

    Queue arr[5];
    size_t arrsizes[5] = {0, 0, 0, 0, 0};
    for (size_t i = 0; i < k; i++) {
        if (queue_init(arr + i) == ALLOC_ERROR) return ALLOC_ERROR;
    }
    char buf[STR_LEN];
    int c;
    size_t arr_i = 0, buf_i = 0;
    while ((c = fgetc(fp1)) != EOF)
    {
        if (c == '\n') {
            buf[buf_i] = '\0';
            if (queue_append(&arr[arr_i], buf) != OK) { queue_destroy(&arr[arr_i]); return ALLOC_ERROR; }
            arrsizes[arr_i]++;
            buf_i = 0;
            arr_i = (arr_i + 1) % k;
        }
        else {
            if (buf_i >= STR_LEN - 2) return SIZE_ERROR;
            buf[buf_i] = (char) c;
            buf_i++;
        }
    }
    if (buf_i != 0) {
        buf[buf_i] = '\0';
        queue_append(&arr[arr_i], buf);
        arrsizes[arr_i]++;
    }
    fclose(fp1);

    for (size_t i = 0; i < k; i++) {
        arr_i = 0;
        while (arr_i < arrsizes[i]) {
            fprintf(fp2, "%s\n", arr[i].data[arr_i]);
            arr_i++;
        }
    }

    fclose(fp2);
    for (size_t i = 0; i < k; i++) queue_destroy(&arr[i]);
    return OK;
}

int writemodk_shell() {
    char filename1[PATH_LEN];
    char filename2[PATH_LEN];
    char line[32];
    int k;

    printf("enter input file: ");
    if (fgets(filename1, sizeof(filename1), stdin) == NULL) return INPUT_ERROR;
    filename1[strcspn(filename1, "\n")] = '\0';

    printf("enter output file: ");
    if (fgets(filename2, sizeof(filename2), stdin) == NULL) return INPUT_ERROR;
    filename2[strcspn(filename2, "\n")] = '\0';

    printf("enter k (1..5): ");
    if (fgets(line, sizeof(line), stdin) == NULL) return INPUT_ERROR;
    if (sscanf(line, "%d", &k) != 1) return INPUT_ERROR;

    if (k < 1 || k > 5) {
        printf("k must be between 1 and 5\n");
        return INDEX_ERROR;
    }

    return writemodk(filename1, filename2, k);
}

// 4 PFLFYBT

typedef struct {
    char * data;
    size_t size;
    size_t capacity;
} CharStack;

int char_stack_init(CharStack * s) {
    s ->     size = 0;
    s -> capacity = 2;
    s ->     data = (char *) malloc(2);

    if (s -> data == NULL) return ALLOC_ERROR;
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

int skobki(char * s, int * res) {
    CharStack st;
    if (char_stack_init(&st) == ALLOC_ERROR) return ALLOC_ERROR;
    size_t i;
    *res = 1;

    while (s[i] != '\0') {
        if (s[i] == '(' || s[i] == '{' || s[i] == '[') {
            char_push(&st, s[i]);
        }
        else if (s[i] == ')') {
            char c;
            char_pop(&st, &c);
            if (c != '(') {
                *res = -1;
                return OK;
            }
        }
        else if (s[i] == '}') {
            char c;
            char_pop(&st, &c);
            if (c != '{') {
                *res = -1;
                return OK;
            }
        }
        else if (s[i] == ']') {
            char c;
            char_pop(&st, &c);
            if (c != '[') {
                *res = -1;
                return OK;
            }
        }
        i++;
    }
    if (st.size != 0) *res = -1;
    
    return OK;
}


int main() {
    int err, res;
    // err = josephus(13, 3, &res);
    // printf("%d\n", res);
    wordlist();
    // writemodk_shell();
    // char * s = "((kwa{) k[wa])";
    // skobki(s, &res);
    // printf("%d\n", res);
    return 0;
}