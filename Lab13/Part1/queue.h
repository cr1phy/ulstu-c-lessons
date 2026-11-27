#pragma once

#define QUEUE_TYPE int
#define MAX_NUM 128

struct Queue {
	QUEUE_TYPE queue[MAX_NUM];
	int first;
	int last;
};

struct Queue* CreateQueue();
void ClearQueue(struct Queue* q);
void DestroyQueue(struct Queue* q);

void Enqueue(struct Queue* q, QUEUE_TYPE value);
QUEUE_TYPE Dequeue(struct Queue* q);
int EmptyQueue(struct Queue* q);
