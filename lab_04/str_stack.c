#include "common.h"

void strstack_init(StrStack *s) {
    s->arr = NULL;
    s->len = 0;
    s->size = 0;
}

bool strstack_empty(const StrStack *s) {
    return s->len == 0;
}

bool strstack_full(const StrStack *s) {
    return s->len == s->size;
}

void strstack_push(StrStack *s, char *str) {
    if (strstack_full(s)) {
        s->size += STACK_EXTEND_LEN;
        s->arr = (void*)realloc(s->arr, s->size*sizeof(s->arr[0]));
        if (s->arr == NULL) {
            s->len = 0;
            s->size = 0;
            return;
        }
    }

    s->arr[s->len] = str;
    s->len++;
}

char *strstack_top(const StrStack *s) {
    return s->arr[s->len-1];
}

char *strstack_pop(StrStack *s) {
    if (strstack_empty(s)) {
        return NULL;
    }

    const char *rv = strstack_top(s);
    s->len--;
    return rv;
}


void strstack_clear(StrStack *s) {
    for (int i = 0; i < s->len; i++) {
        free(s->arr[i]);
    }
    free(s->arr);
    s->len = 0;
    s->size = 0;
}
