//
// Точка входа. Одна программа — два режима:
//
//   Lab14.exe                      — РАННЕР: перебрать все реализации x тексты x словари
//   Lab14.exe <реализация>         — РАННЕР только для одной реализации (например, hash13)
//   Lab14.exe <реализация> <словарь> <текст> [выходной.html]
//                                  — ОДИН замер (так раннер и запускает сам себя)
//
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>   // SetConsoleOutputCP
#endif

#include "Dict.h"
#include "TextProcessing.h"
#include "Runner.h"

// Порядок = порядок прогона и таблиц в выводе раннера
const DictOps* const ALL_DICTS[] = {
	&DictFile,
	&DictArray,
	&DictSortedArray,
	&DictList,
	&DictTree,
	&DictHash,
	&DictHash13,
	&DictHash1,
	&DictHashFirstChar,
	&DictHashFnv,
	&DictHashOpen,
	&DictHashOpen20k,
};
const int ALL_DICTS_COUNT = sizeof(ALL_DICTS) / sizeof(ALL_DICTS[0]);

const DictOps* FindDict(const char* name) {
	for (int i = 0; i < ALL_DICTS_COUNT; i++) {
		if (strcmp(ALL_DICTS[i]->name, name) == 0)
			return ALL_DICTS[i];
	}
	return NULL;
}

static void printUsage(void) {
	printf("Использование:\n");
	printf("  Lab14                         - прогнать всё (раннер)\n");
	printf("  Lab14 <реализация>            - прогнать одну реализацию\n");
	printf("  Lab14 <реализация> <словарь> <текст> [out.html] - один замер\n");
	printf("Реализации:");
	for (int i = 0; i < ALL_DICTS_COUNT; i++)
		printf(" %s", ALL_DICTS[i]->name);
	printf("\n");
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
	// Исходники в UTF-8 (флаг /utf-8 в проекте), а консоль Windows по умолчанию в cp866.
	// Переключаем консоль на UTF-8, чтобы русский текст не превращался в кракозябры.
	SetConsoleOutputCP(CP_UTF8);
#endif

	// Режим «один замер»: 3 или 4 аргумента после имени программы
	if (argc == 4 || argc == 5) {
		const DictOps* dict = FindDict(argv[1]);
		if (dict == NULL) {
			printf("Нет реализации \"%s\"\n", argv[1]);
			printUsage();
			return 1;
		}
		const char* outPath = (argc == 5) ? argv[4] : "out.html";
		return RunOne(dict, argv[2], argv[3], outPath) ? 0 : 1;
	}

	// Режим «раннер»
	if (argc == 1)
		return RunAll(argv[0], NULL);

	if (argc == 2) {
		if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0) {
			printUsage();
			return 0;
		}
		const DictOps* dict = FindDict(argv[1]);
		if (dict == NULL) {
			printf("Нет реализации \"%s\"\n", argv[1]);
			printUsage();
			return 1;
		}
		return RunAll(argv[0], dict);
	}

	printUsage();
	return 1;
}
