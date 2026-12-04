//
// Реализация 3. Словарь на хэш-таблице (метод цепочек) + модификации для отчёта
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdlib.h>
#include "Dict.h"

/*
В лекции размер таблицы задаётся #define MAX_HASH, а для эксперимента
его правят руками и пересобирают: 13267 -> 13 -> 1, потом меняют хэш-функцию.
Чтобы раннер прогнал все варианты за один запуск, размер и хэш-функция
стали переменными: их выставляет Create конкретного варианта (внизу файла).
Insert / Member / Destroy у всех вариантов общие.
*/

struct Node {
	char* word;
	struct Node* next;
};

typedef unsigned long (*HashFunc)(const char* word);

static struct Node** first = NULL;  // массив списков (цепочек), выделяется в Create
static unsigned long tableSize = 0; // сколько ячеек в массиве (бывший MAX_HASH)
static HashFunc hashFunc = NULL;    // какую хэш-функцию используем

// ---------- Хэш-функции ----------

// Из лекции: h = 31*h + код символа (полиномиальный хэш).
// (unsigned char) — чтобы русские буквы (коды 128..255 в cp1251) не стали
// отрицательными числами: char в MSVC знаковый.
static unsigned long hashPoly31(const char* word) {
	unsigned long h = 0;
	for (int i = 0; word[i] != '\0'; i++)
		h = 31 * h + (unsigned char)word[i];
	return h;
}

// «Хэш 4» со слайда: учитывается только первая буква.
// Все слова на 't' попадают в одну цепочку, на 'a' — в другую и т.д.
// Используется максимум ~52 ячейки из 13267.
static unsigned long hashFirstChar(const char* word) {
	return (unsigned char)word[0];
}

// 12*. «Своя» хэш-функция из открытых источников: FNV-1a (32 бит).
// Для каждого байта: h ^= байт; h *= 16777619 (простое число FNV).
// Хорошо перемешивает биты, поэтому слова распределяются по ячейкам ровнее.
static unsigned long hashFnv1a(const char* word) {
	unsigned long h = 2166136261UL;       // «offset basis» FNV
	for (int i = 0; word[i] != '\0'; i++) {
		h ^= (unsigned char)word[i];
		h *= 16777619UL;
		h &= 0xFFFFFFFFUL;                // на Linux long 64-битный — держим 32 бита
	}
	return h;
}

// ---------- Общие операции ----------

static void createTable(unsigned long size, HashFunc func) {
	tableSize = size;
	hashFunc = func;
	// calloc сразу заполняет нулями, т.е. все first[i] = NULL
	first = (struct Node**)calloc(tableSize, sizeof(struct Node*));
}

static void Insert(char* word) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	if (!newNode)
		return;
	newNode->word = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy(newNode->word, word);

	// Номер цепочки = хэш % размер таблицы. Вставляем в начало цепочки — O(1).
	unsigned long index = hashFunc(word) % tableSize;
	newNode->next = first[index];
	first[index] = newNode;
}

// O(длина цепочки). Если слова распределены ровно — O(N / tableSize) ~ O(1).
static int Member(char* word) {
	unsigned long index = hashFunc(word) % tableSize;
	struct Node* ptr = first[index];
	while (ptr != NULL) {
		if (strcmp(ptr->word, word) == 0)
			return 1;
		ptr = ptr->next;
	}
	return 0;
}

static void Destroy(void) {
	for (unsigned long i = 0; i < tableSize; i++) {
		while (first[i] != NULL) {
			struct Node* delNode = first[i];
			first[i] = first[i]->next;
			free(delNode->word);   // слово тоже выделялось через calloc — освобождаем
			free(delNode);
		}
	}
	free(first);
	first = NULL;
}

// ---------- Варианты для отчёта ----------
// Указатель на функцию в структуре не может «запомнить» параметры,
// поэтому на каждый вариант — своя маленькая Create.

static void CreateBase(const char* p)      { (void)p; createTable(13267, hashPoly31); }
static void Create13(const char* p)        { (void)p; createTable(13, hashPoly31); }
static void Create1(const char* p)         { (void)p; createTable(1, hashPoly31); }
static void CreateFirstChar(const char* p) { (void)p; createTable(13267, hashFirstChar); }
static void CreateFnv(const char* p)       { (void)p; createTable(13267, hashFnv1a); }

const DictOps DictHash          = { "hash",      "Хэш",                          1, CreateBase,      Insert, Member, Destroy };
const DictOps DictHash13        = { "hash13",    "Хэш 2 (13 ячеек)",             1, Create13,        Insert, Member, Destroy };
const DictOps DictHash1         = { "hash1",     "Хэш 3 (1 ячейка)",             1, Create1,         Insert, Member, Destroy };
const DictOps DictHashFirstChar = { "hashfirst", "Хэш 4 (по первой букве)",      1, CreateFirstChar, Insert, Member, Destroy };
const DictOps DictHashFnv       = { "hashfnv",   "Хэш 12* (FNV-1a, 13267 ячеек)", 1, CreateFnv,       Insert, Member, Destroy };
