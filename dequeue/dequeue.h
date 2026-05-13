
#ifndef DEQUEUE_H
#define DEQUEUE_H

struct Dequeue_t {
    void *head;
    void *tail;
};

extern void Dequeue_Reset(struct Dequeue_t *dequeue);

extern void Dequeue_PushBack(struct Dequeue_t *dequeue, void *data);

extern void Dequeue_PushFront(struct Dequeue_t *deqeue, void *data);

extern void *Dequeue_PeekFront(struct Dequeue_t *dequeue);

extern void *Dequeue_PeekBack(struct Dequeue_t *dequeue);

extern void *Dequeue_PopFront(struct Dequeue_t *dequeue);

extern void *Dequeue_PopBack(struct Dequeue_t *dequeue);

extern int Dequeue_IsEmpty(struct Dequeue_t *dequeue);

extern void Dequeue_Free(struct Dequeue_t *dequeue);


#endif
