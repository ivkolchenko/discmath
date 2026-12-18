#include "common.h"

void pstack_init(PointerStack *s) {
    s->arr = NULL;
    s->len = 0;
    s->size = 0;
}

bool pstack_empty(const PointerStack *s) {
    return s->len == 0;
}

bool pstack_full(const PointerStack *s) {
    return s->len == s->size;
}

bool pstack_push(PointerStack *s, void *str) {
    if (pstack_full(s)) {
        if (s->size > SIZE_MAX / sizeof(s->arr[0]) - STACK_EXTEND_LEN)
            return false;
        size_t new_size = s->size + STACK_EXTEND_LEN;
        void **new_arr = (void**)realloc(s->arr, new_size * sizeof(s->arr[0]));
        if (new_arr == NULL) return false;
        s->arr = new_arr;
        s->size = new_size;
    }

    s->arr[s->len] = str;
    s->len++;
    return true;
}

void *pstack_top(const PointerStack *s) {
    return s->arr[s->len-1];
}

void *pstack_pop(PointerStack *s) {
    if (pstack_empty(s)) {
        return NULL;
    }

    void *rv = pstack_top(s);
    s->len--;
    return rv;
}


void pstack_clear(PointerStack *s) {
    for (size_t i = 0; i < s->len; i++) {
        free(s->arr[i]);
    }
    pstack_clear_storage(s);
}

void pstack_clear_storage(PointerStack *s) {
    free(s->arr);
    pstack_init(s);
}
