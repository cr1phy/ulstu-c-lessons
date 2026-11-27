#include <Windows.h>
#include <stdio.h>
#include <string.h>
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
	if (n < 1 || n >= MAX_NUM || k < 1) {
		printf("Некорректные данные: n от 1 до %d, k >= 1.\n", MAX_NUM - 1);
		return;
	}

	struct Queue* q = CreateQueue();

	int survivors = n;

	for (int i = 1; i <= n; i++)
		Enqueue(q, i);

	while (survivors != 1) {
		int rotations = (k - 1) % survivors;
		for (int i = 0; i < rotations; i++)
			Enqueue(q, Dequeue(q));
		printf("(%d) %d\n", survivors, Dequeue(q));
		survivors--;
	}

	printf("Победитель: %d\n", Dequeue(q));

	DestroyQueue(q);
}

void L1312_Josephus() {
	int n, k;
	printf("Сколько человек в пещере?\n>>> ");
	if (scanf_s("%d", &n) != 1) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Каждый какой должен выбыть?\n>>> ");
	if (scanf_s("%d", &k) != 1) {
		printf("Ожидалось целое число.\n");
		return;
	}
	Josephus(n, k);
}

void L1313_RotateK() {
	int start, end, k;
	
	printf("Начало\n>>> ");
	if (scanf_s("%d", &start) != 1) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Конец\n>>> ");
	if (scanf_s("%d", &end) != 1) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Первые K элементов\n>>> ");
	if (scanf_s("%d", &k) != 1) {
		printf("Ожидалось целое число.\n");
		return;
	}

	long long count = (long long)end - start + 1;
	if (start > end || k < 0 || k > count) {
		printf("Некорректный диапазон или K.\n");
		return;
	}
	if (count - k >= MAX_NUM) {
		printf("В очередь помещается не более %d элементов.\n", MAX_NUM - 1);
		return;
	}

	struct Stack* st = CreateStack();
	struct Queue* q = CreateQueue();

	for (long long x = start; x <= end; x++) {
		if (k != 0) {
			Push(st, (int)x);
			k--;
		}
		else
			Enqueue(q, (int)x);
	}

	while (!isEmpty(st))
		printf("%d ", Pop(st));
	while (!EmptyQueue(q))
		printf("%d ", Dequeue(q));
	printf("\n");

	DestroyStack(st);
	DestroyQueue(q);
} 

int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	L1311_Parents();
	L1312_Josephus();
	L1313_RotateK();

	return 0;
}