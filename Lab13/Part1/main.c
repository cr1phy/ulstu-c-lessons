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
		if (strcmp(prompt, "\0") == 0) {
			printf(">>> ");
			continue;
		}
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

static int readInt(int* value) {
	int result = scanf_s("%d", value);
	if (result == EOF)
		return 0;
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}
	return result == 1;
}

void L1312_Josephus() {
	int n, k;
	printf("Сколько человек в пещере?\n>>> ");
	if (!readInt(&n)) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Каждый какой должен выбыть?\n>>> ");
	if (!readInt(&k)) {
		printf("Ожидалось целое число.\n");
		return;
	}
	Josephus(n, k);
}

void L1313_RotateK() {
	int start, end, k;
	
	printf("Начало\n>>> ");
	if (!readInt(&start)) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Конец\n>>> ");
	if (!readInt(&end)) {
		printf("Ожидалось целое число.\n");
		return;
	}
	printf("Первые K элементов\n>>> ");
	if (!readInt(&k)) {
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

int main(void) {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	for (;;) {
		int item;
		printf("\n========== ЛР 13.1. Стек и очередь ==========\n");
		printf("1: 13.1.1 - Проверка скобочной последовательности\n");
		printf("2: 13.1.2 - Задача Иосифа Флавия\n");
		printf("3: 13.1.3* - Разворот первых K элементов\n");
		printf("0: Выход\n>>> ");

		int result = scanf_s("%d", &item);
		if (result == EOF)
			break;

		// Убираем остаток строки перед следующим вводом.
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF) {}

		if (result != 1) {
			printf("Ошибка ввода: требуется целое число.\n");
			continue;
		}

		switch (item) {
		case 0: return 0;
		case 1:
			printf("Введите скобочную последовательность (exit - назад в меню).\n");
			L1311_Parents();
			break;
		case 2: L1312_Josephus(); break;
		case 3: L1313_RotateK(); break;
		default: printf("Неизвестная команда.\n"); break;
		}
	}

	return 0;
}