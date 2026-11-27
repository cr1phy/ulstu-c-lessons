#include <stdlib.h>
#include <stdio.h>
#include "queue.h"

struct Queue* CreateQueue() {
	struct Queue* queue = (struct Queue*)malloc(sizeof(struct Queue));

	queue->first = 0;
	queue->last = 0;

	return queue;
}

void ClearQueue(struct Queue* q) {
	q->first = 0;
	q->last = 0;
}

void DestroyQueue(struct Queue* q) {
	ClearQueue(q);
	free(q);
}

int EmptyQueue(struct Queue* q) {
	return q->first == q->last;
}

void Enqueue(struct Queue* q, QUEUE_TYPE value) {
	if ((q->first == 0 && q->last == MAX_NUM - 1) ||
		(q->last == q->first - 1)) {
		printf("queue overflow\n");
		return;
	}
	q->queue[q->last++] = value;
	if (q->last == MAX_NUM)
		q->last = 0;
}

QUEUE_TYPE Dequeue(struct Queue* q) {
	if (q->first == q->last)
		return ' ';

	QUEUE_TYPE value = q->queue[q->first++];
	if (q->first == MAX_NUM)
		q->first = 0;
	return value;
}