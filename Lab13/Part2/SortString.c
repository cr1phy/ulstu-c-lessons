#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "SortString.h"

#define MAX_LEN_WORD 80
#define MAX_WORDS 20000

char words[MAX_WORDS][MAX_LEN_WORD];
int n = 0;

char a[MAX_WORDS][MAX_LEN_WORD];

// Возвращает 0 - если ch - не буква.
// Возвращает 1 - если ch - буква.
// Корректно работает для латинских букв (с кодами < 128)
// И для русских букв из кодировки ANSI
int is_alphabetic(unsigned char ch) {
	if (isalpha(ch))
		return 1;

	// ANSI кодировка!!!
	if (ch >= 192 && ch <= 223)
		return 1;
	if (ch >= 224 && ch <= 255)
		return 1;

	return 0;
}

// Возвращает 1 - если  из файла прочитан разделитель.
// В этом случае в token возвращается строка, содержащая 
// этот разделитель.
// Если в файле был не разделитель - возвращает 0.
// В этом случае состояние token неопределено.
int getNextDelim(FILE* fp, char token[])
{
	int ch = getc(fp);
	if (ch == EOF) {
		return 0;
	}
	if (is_alphabetic((unsigned char)ch)) {
		ungetc(ch, fp);
		return 0;
	}
	token[0] = (unsigned char)ch;
	token[1] = '\0';
	return 1;
}

// Возвращает 1 - если  из файла прочитано слово.
// В этом случае в token возвращается строка, содержащая 
// это слово. Гарантируется что слово не болеее maxLen символов.
// Если в файле не было буквы - возвращает 0.
// В этом случае token содержит пустую строку.
int getNextWord(FILE* fp, char token[], int maxLen)
{
	int i = 0;
	int ch;
	while (((ch = getc(fp)) != EOF) && (i < maxLen - 1)) {
		if (!is_alphabetic((unsigned char)(ch))) {
			break;
		}
		token[i++] = ch;
	}
	ungetc(ch, fp);
	token[i] = '\0';
	if (i == 0)
		return 0;
	return 1;
}


int LoadWords(char* filename) {
	// открыть файл
	FILE* fin = fopen(filename, "rt");
	if (fin == NULL) {
		// если файл не смогли открыть - сообщаем об этом
		printf("File %s doesn't opened!\n", filename);
		return 0;
	}

	char token[MAX_LEN_WORD];
	// пока не конец файла
	while (!feof(fin)) {
		// пока есть разделитель - берем его
		while (getNextDelim(fin, token)) {
		}
		// если есть слово - берем его
		if (getNextWord(fin, token, MAX_LEN_WORD)) {
			if (n < MAX_WORDS) {
				strcpy(words[n], token);
				n++;
			}
			else {
				printf("Words are more than elements in array!!\n");
				fclose(fin);
				return 0;
			}
		}
	}
	// Закрываем файл с текстом
	fclose(fin);
	return 1;
}

void fillArrayStrings() {
	for (int i = 0; i < n; i++) {
		strcpy(a[i], words[i]);
	}
}

int isSortedStrings() {
	for (int i = 0; i < n - 1; i++) {
		if (strcmp(a[i], a[i + 1]) > 0) {
			return 0;
		}
	}
	return 1;
}

int ArraysAreEqual() {
	static int counts_in_words[MAX_WORDS];
	static int counts_in_a[MAX_WORDS];

	for (int i = 0; i < n; i++) {
		counts_in_words[i] = 0;
		counts_in_a[i] = 0;
	}

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (strcmp(words[i], words[j]) == 0) {
				counts_in_words[i]++;
			}
			if (strcmp(words[i], a[j]) == 0) {
				counts_in_a[i]++;
			}
		}
	}

	for (int i = 0; i < n; i++) {
		if (counts_in_words[i] != counts_in_a[i]) {
			return 0;
		}
	}

	return 1;
}

void SelectionSortStrings() {
	for (int i = 0; i < n; i++) {
		int iMin = i;

		for (int j = i + 1; j < n; j++)
			if (strcmp(a[j], a[iMin]) < 0)
				iMin = j;
	
		if (i != iMin) {
			char temp[MAX_LEN_WORD];
			strcpy(temp, a[i]);
			strcpy(a[i], a[iMin]);
			strcpy(a[iMin], temp);
		}
	}
}

void InsertSortStrings() {
	for (int i = 1; i < n; i++) {
		int current = i;
		while (current > 0 && strcmp(a[current - 1], a[current]) > 0) {
			char temp[MAX_LEN_WORD];
			strcpy(temp, a[current - 1]);
			strcpy(a[current - 1], a[current]);
			strcpy(a[current], temp);
			current--;
		}
	}
}

void BubbleSortStrings() {
	for (int i = 0; i < (n - 1); i++) {
		for (int j = 0; j < (n - i - 1); j++) {
			if (strcmp(a[j], a[j + 1]) > 0) {
				char temp[MAX_LEN_WORD];
				strcpy(temp, a[j]);
				strcpy(a[j], a[j + 1]);
				strcpy(a[j + 1], temp);
			}
		}
	}
}

void merge(char a[][MAX_LEN_WORD], int lo, int mid, int hi) {
	char (*temp)[MAX_LEN_WORD] = malloc((hi - lo + 1) * sizeof(*temp));
	if (temp == NULL) {
		printf("Not enough memory!\n");
		exit(1);
	}

	int i = lo, j = mid + 1, k = 0;
	while (i <= mid && j <= hi) {
		if (strcmp(a[i], a[j]) <= 0)
			strcpy(temp[k++], a[i++]);
		else
			strcpy(temp[k++], a[j++]);
	}

	while (i <= mid)
		strcpy(temp[k++], a[i++]);
	while (j <= hi)
		strcpy(temp[k++], a[j++]);
	for (k = 0; k <= hi - lo; k++)
		strcpy(a[lo + k], temp[k]);

	free(temp);
}

void mergesort(char a[][MAX_LEN_WORD], int lo, int hi) {
	if (lo >= hi) return;
	int mid = lo + (hi - lo) / 2;
	mergesort(a, lo, mid);
	mergesort(a, mid + 1, hi);
	merge(a, lo, mid, hi);
}

void MergeSortStrings() {
	mergesort(a, 0, n - 1);
}

void QuickSortStrings() {
	qsort(a, n, sizeof(a[0]), strcmp);
}