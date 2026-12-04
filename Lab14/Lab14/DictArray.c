//
// Реализация 4. Словарь на неотсортированном массиве
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include "Dict.h"

// В dict4*.txt 19733 слова — с прежними 10000 массив бы переполнился.
#define MAX_WORDS 20000

// Слова. static — чтобы не конфликтовать с таким же массивом в DictSortedArray.c
static char words[MAX_WORDS][MAX_LEN_WORD + 1];
// Количество слов в словаре
static int numWords = 0;

static void Create(const char* dictPath) {
	(void)dictPath;
	numWords = 0;
}

// Память статическая, освобождать нечего — просто «забываем» слова.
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
