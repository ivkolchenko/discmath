#include "common.h"

void buffer_init(StringBuffer *s) {
    s->string = (void*)malloc(2*sizeof(char));
    if (s->string == NULL) {
        s->size = 0;
    } else s->size = 2;
    s->len = 0;
    s->size = 0;
}

void buffer_push(StringBuffer *s, char c) {
    if (s->len >= s->size) {
        if (s->size > 0) s->size *= 2;
        else s->size += 2;
        s->string = (void*)realloc(s->string, s->size*sizeof(s->string[0]));
        if (s->string == NULL) {
            s->len = 0;
            s->size = 0;
            return;
        }
    }

    s->string[s->len] = c;
    s->len++;
}

char *buffer_stop(StringBuffer *s) {
    buffer_push(s, 0);
    return s->string;
}

void buffer_clear(StringBuffer *s) {
    free(s->string);
    s->len = 0;
    s->size = 0;
}