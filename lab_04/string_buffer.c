#include "common.h"

void buffer_init(StringBuffer *s) {
    *s = (StringBuffer){0};
}

bool buffer_push(StringBuffer *s, char c) {
    if (s->len == s->size) {
        if (s->size > SIZE_MAX / 2) return false;
        size_t new_size = s->size == 0 ? 2 : s->size * 2;
        char *new_string = realloc(s->string, new_size);
        if (new_string == NULL) return false;
        s->string = new_string;
        s->size = new_size;
    }

    s->string[s->len] = c;
    s->len++;
    return true;
}

char *buffer_stop(StringBuffer *s) {
    if (!buffer_push(s, '\0')) return NULL;
    char *result = s->string;
    buffer_init(s);
    return result;
}

void buffer_clear(StringBuffer *s) {
    free(s->string);
    buffer_init(s);
}
