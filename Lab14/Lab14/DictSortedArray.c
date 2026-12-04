//
// Реализация 5. Словарь на отсортированном массиве
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include "Dict.h"

#define MAX_WORDS 20000

// Слова (static — свой массив, не тот, что в DictArray.c)
static char words[MAX_WORDS][MAX_LEN_WORD];
// Количество слов в словаре
static int numWords = 0;

static void Create(const char* dictPath) {
	(void)dictPath;
	numWords = 0;
}

static void Destroy(void) {
	numWords = 0;
}

/*
INSERT — вставка с сохранением порядка (один шаг сортировки вставками).
Идём с конца массива и сдвигаем вправо все слова, которые больше нового.
  - словарь dictNa (по возрастанию): каждое новое слово больше всех — сдвигов 0, O(1);
  - словарь dictNb (по убыванию): каждое новое слово меньше всех — сдвигаем ВСЁ, O(N);
    итого загрузка O(N^2). Это хорошо видно в отчёте на dict3b.
*/
static void Insert(char* word) {
	if (numWords >= MAX_WORDS)
		return;

	int i = numWords;
	while ((i > 0) && (strcmp(word, words[i - 1]) < 0)) {
		strcpy(words[i], words[i - 1]);
		i--;
	}
	strcpy(words[i], word);
	++numWords;
}

/* MEMBER — двоичный поиск, O(log N). */
static int Member(char* word) {
	int left = 0;
	int right = numWords - 1;

	while (left <= right) {
		int middle = (left + right) / 2;

		int dif = strcmp(words[middle], word);
		if (dif == 0) {
			return 1;
		}
		else if (dif < 0) {
			left = middle + 1;   // искомое правее середины
		}
		else {
			right = middle - 1;  // искомое левее середины
		}
	}
	return 0;
}

const DictOps DictSortedArray = { "sorted", "Отсортированный массив", 1, Create, Insert, Member, Destroy };
