//
// Реализация 0. «Словарь» без загрузки в память:
// на КАЖДОЕ слово текста открываем файл словаря и читаем его с начала.
// (Бывший TextProcessingFile.c — его main и копия getNextWord больше не нужны,
//  общий код чтения слов теперь в TextProcessing.c.)
//
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "Dict.h"
#include "TextProcessing.h"

// Путь к файлу словаря. Раньше был захардкожен, теперь его передаёт Create.
static char filenameDict[1024];

static void Create(const char* dictPath) {
	strncpy(filenameDict, dictPath, sizeof(filenameDict) - 1);
	filenameDict[sizeof(filenameDict) - 1] = '\0';
}

// Ничего не храним — ни вставлять, ни освобождать нечего.
static void Insert(char* word) { (void)word; }
static void Destroy(void) {}

// Проверка, есть ли слово word в словаре, хранящемся в файле filenameDict.
// O(N) по словарю + открытие файла на каждое слово текста — поэтому так медленно.
static int Member(char* word) {
	FILE* fin = fopen(filenameDict, "rt");
	if (fin == NULL) {
		printf("File %s doesn't opened!\n", filenameDict);
		return 0;
	}

	char token[MAX_LEN_WORD];

	while (!feof(fin)) {
		// пропускаем разделители
		while (getNextDelim(fin, token)) {
		}
		// если есть слово — сравниваем
		if (getNextWord(fin, token, MAX_LEN_WORD)) {
			if (strcmp(token, word) == 0) {
				fclose(fin);
				return 1;
			}
		}
	}
	fclose(fin);
	return 0;
}

// loadsIntoMemory = 0: словарь заранее не грузим (иначе это уже не «реализация 0»)
const DictOps DictFile = { "file", "Файл (без загрузки в память)", 0, Create, Insert, Member, Destroy };
