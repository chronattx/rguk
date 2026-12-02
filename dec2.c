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

int main() {
    return 0;
}