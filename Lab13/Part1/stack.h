#pragma once

#define STACK_TYPE char

struct Node {
	STACK_TYPE data;
	struct Node* next;
};

struct Stack {
	struct Node* top;
};

struct Stack* CreateStack();
void DestroyStack(struct Stack* st);

void Push(struct Stack* st, STACK_TYPE value);
STACK_TYPE Pop(struct Stack* st);
int isEmpty(struct Stack* st);
