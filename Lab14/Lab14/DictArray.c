//
// Реализация 4. Словарь на неотсортированном массиве
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include "Dict.h"

#define MAX_WORDS 20000

static char words[MAX_WORDS][MAX_LEN_WORD + 1];
static int numWords = 0;

static void Create(const char* dictPath) {
	(void)dictPath;
	numWords = 0;
}

static void Destroy(void) {
	numWords = 0;
}

/* MEMBER — линейный поиск, O(N). */
static int Member(char* word) {
	for (int i = 0; i < numWords; i++) {
		if (strcmp(words[i], word) == 0) {
			return 1;
		}
	}
	return 0;
}

/* INSERT — сначала проверяем, нет ли слова уже (O(N)), потом дописываем в конец.
Из-за этой проверки загрузка словаря — O(N^2): для dict3 это ~48 млн сравнений. */
static void Insert(char* word) {
	if (!Member(word)) {
		if (numWords < MAX_WORDS) {
			strcpy(words[numWords], word);
			numWords++;
		}
	}
}

const DictOps DictArray = { "array", "Неотсортированный массив", 1, Create, Insert, Member, Destroy };
