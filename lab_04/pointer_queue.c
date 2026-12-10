#include "common.h"

void pqueue_init(PointerQueue *q) {
    q->arr = nullptr;
    q->len = 0;
    q->size = 0;
    q->head = 0;
}

bool pqueue_empty(const PointerQueue *q) {
    return q->len == 0;
}

bool pqueue_full(const PointerQueue *q) {
    return q->len == q->size;
}

void pqueue_push(PointerQueue *q, void *c) {
    if (pqueue_full(q)) {
        size_t new_size = q->size + STACK_EXTEND_LEN;
        void **new_arr = malloc(new_size * sizeof(void *));

        if (new_arr == nullptr)
            abort();

        for (size_t i = 0; i < q->len; i++) {
            new_arr[i] = q->arr[(q->head + i) % q->size];
        }

        free(q->arr);
        q->arr = new_arr;
        q->size = new_size;
        q->head = 0;
    }

    q->arr[(q->head + q->len) % q->size] = c;
    q->len++;
}

void *pqueue_front(const PointerQueue *q) {
    if (pqueue_empty(q))
        return nullptr;

    return q->arr[q->head];
}

void *pqueue_pop(PointerQueue *q) {
    if (pqueue_empty(q))
        return nullptr;

    void *rv = pqueue_front(q);

    q->head = (q->head + 1) % q->size;
    q->len--;

    return rv;
}

void pqueue_clear(PointerQueue *q) {
    free(q->arr);
    pqueue_init(q);
}