#include <assert.h>
#include <stdlib.h>
#include "dequeue.h"

struct DequeueNode_t {
    void *stored;
    struct DequeueNode_t *next;
    struct DequeueNode_t *prev;
};

void Dequeue_Reset(struct Dequeue_t *dequeue) {
    dequeue->head = 0;
    dequeue->tail = 0;
}

struct DequeueNode_t *DequeueNode_MallocNode(void *stored) {
    struct DequeueNode_t *node = malloc(sizeof(struct DequeueNode_t));
    node->next = 0;
    node->prev = 0;
    node->stored = stored;
    return node;
}

void Dequeue_PushBack(struct Dequeue_t *dequeue, void *data) {
    struct DequeueNode_t *node = DequeueNode_MallocNode(data);
    if(!dequeue->head) {
        dequeue->head = node;
        dequeue->tail = dequeue->head;
    }
    else {
        ((struct DequeueNode_t*)dequeue->tail)->next = node;
        node->prev = dequeue->tail;
        dequeue->tail = node;
    }
}

void Dequeue_PushFront(struct Dequeue_t *deqeue, void *data) {
    struct DequeueNode_t *node = DequeueNode_MallocNode(data);
    if(!deqeue->head) {
        deqeue->head = node;
        deqeue->tail = deqeue->head;
    }
    else {
        ((struct DequeueNode_t*)deqeue->head)->prev = node;
        node->next = deqeue->head;
        deqeue->head = node;
    }
}

void *Dequeue_PeekFront(struct Dequeue_t *dequeue) {
    if(!dequeue->head) {
        return 0;
    }
    return ((struct DequeueNode_t*)dequeue->head)->stored;
}

void *Dequeue_PeekBack(struct Dequeue_t *dequeue) {
    if(!dequeue->tail) {
        return 0;
    }
    return ((struct DequeueNode_t*)dequeue->tail)->stored;
}

void *Dequeue_PopFront(struct Dequeue_t *dequeue) {
    if(!dequeue->head) {
        return 0;
    }
    void *front = Dequeue_PeekFront(dequeue);
    if(dequeue->head == dequeue->tail) {
        free(dequeue->head);
        dequeue->head = 0;
        dequeue->tail = 0;
    }
    else {
        assert(((struct DequeueNode_t*)dequeue->head)->next->prev == dequeue->head);
        dequeue->head = ((struct DequeueNode_t*)dequeue->head)->next;
        free(((struct DequeueNode_t*)dequeue->head)->prev);
        ((struct DequeueNode_t*)dequeue->head)->prev = 0;
    }
    return front;
}

void *Dequeue_PopBack(struct Dequeue_t *dequeue) {
    if(!dequeue->tail) {
        return 0;
    }
    assert(!((struct DequeueNode_t*)dequeue->tail)->next);
    void *back = Dequeue_PeekBack(dequeue);
    if(dequeue->tail == dequeue->head) {
        free(dequeue->head);
        dequeue->head = 0;
        dequeue->tail = 0;
    }
    else {
        dequeue->tail = ((struct DequeueNode_t*)dequeue->tail)->prev;
        free(((struct DequeueNode_t*)dequeue->tail)->next);
        ((struct DequeueNode_t*)dequeue->tail)->next = 0;
    }

    return back;
}

int Dequeue_IsEmpty(struct Dequeue_t *dequeue) {
    return !dequeue->head;
}

void Dequeue_Free(struct Dequeue_t *dequeue) {
    struct DequeueNode_t *node = dequeue->head;
    while (node) {
        struct DequeueNode_t *next = node->next;
        free(node);
        node = next;
    }
}
