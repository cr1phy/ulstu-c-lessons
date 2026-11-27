#include <Windows.h>
#include <stdio.h>
#include "stack.h"
#include "queue.h"

char pairOf(char c) {
	switch (c) {
	case '}':
		return '{';
	case ']':
		return '[';
	case ')':
		return '(';
	default:
		return ' ';
	}
}

int isPromptCorrect(char* prompt) {
	struct Stack* st = CreateStack();

	for (int i = 0; i < strlen(prompt); i++) {
		switch (prompt[i]) {
		case '{':
		case '[':
		case '(':
			Push(st, prompt[i]);
			break;
		case ']':
		case '}':
		case ')':
		{
			if (isEmpty(st) || Pop(st) != pairOf(prompt[i])) {
				DestroyStack(st);
				return 0;
			}
		}
		break;
		}
	}

	int result = isEmpty(st);
	DestroyStack(st);

	return result;
}

void L1311_Parents() {
	char prompt[256];

	printf(">>> ");
	while (fgets(prompt, sizeof prompt, stdin)) {
		prompt[strcspn(prompt, "\n")] = '\0';
		if (strcmp(prompt, "\0") == 0) continue;
		if (strcmp(prompt, "exit") == 0) break;
		printf(isPromptCorrect(prompt) ? "YES\n" : "NO\n");
		printf(">>> ");
	}
}

void Josephus(int n, int k) {
	struct Queue* q = CreateQueue();

	int survivors = n,
		current = 0,
		index = 0;

	for (int i = 1; i <= n; i++)
		Enqueue(q, i);

	while (survivors != 1) {
		index++;
		if (index == k) {
			printf("(%d) %d\n", survivors, Dequeue(q));
			survivors--;
			index = 0;
		}
		else {
			Enqueue(q, Dequeue(q));
		}
	}

	printf("Победитель: %d\n", Dequeue(q));

	DestroyQueue(q);
}

void L1312_Josephus() {
	int n, k;
	printf("Сколько человек в пещере?\n>>> ");
	scanf_s("%d", &n);
	printf("Каждый какой должен выбыть?\n>>> ");
	scanf_s("%d", &k);
	Josephus(n, k);
}

void L1313_RotateK() {
	int start, end, k;
	
	printf("Начало\n>>> ");
	scanf_s("%d", &start);
	printf("Конец\n>>> ");
	scanf_s("%d", &end);
	printf("Первые K элементов\n>>> ");
	scanf_s("%d", &k);

	struct Stack* st = CreateStack();
	struct Queue* q = CreateQueue();

	for (int x = start; x <= end; x++) {
		if (k != 0) {
			Push(st, x);
			k--;
		}
		else
			Enqueue(q, x);
	}

	while (!isEmpty(st))
		printf("%d ", Pop(st));
	while (!EmptyQueue(q))
		printf("%d ", Dequeue(q));
	printf("\n");
} 

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	L1311_Parents();
	L1312_Josephus();
	L1313_RotateK();

	return 0;
}