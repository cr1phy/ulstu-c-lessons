#include <stdlib.h>
#include "stack.h"

struct Stack* CreateStack() {
	struct Stack* st = (struct Stack*)malloc(sizeof(struct Stack));
	if (!st)
		return NULL;
	st->top = NULL;

	return st;
}

void DestroyStack(struct Stack* st) {
	while (st->top != NULL) {
		struct Node* delNode = st->top;
		st->top = st->top->next;
		free(delNode);
	}
	free(st);
}

void Push(struct Stack* st, STACK_TYPE value) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));

	newNode->data = value;
	newNode->next = st->top;

	st->top = newNode;
}

STACK_TYPE Pop(struct Stack* st) {
	STACK_TYPE value = st->top->data;

	struct Node* delNode = st->top;
	st->top = st->top->next;
	free(delNode);

	return value;
}

int isEmpty(struct Stack* st) {
	return st->top == NULL;
}