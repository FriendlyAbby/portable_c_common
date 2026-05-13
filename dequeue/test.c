
#include "dequeue.h"
#include <stdio.h>

int main(void) {
	struct Dequeue_t dequeue;
	Dequeue_Reset(&dequeue);
	
	int a = 1;
	int b = 2;
	int c = 3;
	Dequeue_PushFront(&dequeue, &a);
	Dequeue_PushFront(&dequeue, &b);
	Dequeue_PushFront(&dequeue, &c);

	while (!Dequeue_IsEmpty(&dequeue)) {
		int popped = *(int*)Dequeue_PopBack(&dequeue);
		printf("%d\n", popped);
	}

	Dequeue_Free(&dequeue);
	return 0;
}
