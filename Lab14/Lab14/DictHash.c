//
// Реализация 3. Словарь на хэш-таблице (метод цепочек) + модификации для отчёта
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "Dict.h"

struct Node {
	char* word;
	struct Node* next;
};

typedef unsigned long (*HashFunc)(const char* word);

static struct Node** first = NULL;  // массив списков (цепочек), выделяется в Create
static unsigned long tableSize = 0; // сколько ячеек в массиве (бывший MAX_HASH)
static HashFunc hashFunc = NULL;    // какую хэш-функцию используем

static unsigned long hashPoly31(const char* word) {
	unsigned long h = 0;
	for (int i = 0; word[i] != '\0'; i++)
		h = 31 * h + (unsigned char)word[i];
	return h;
}

// «Хэш 4» со слайда: учитывается только первая буква.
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
		//h &= 0xFFFFFFFFUL;
	}
	return h;
}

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
			free(delNode->word);
			free(delNode);
		}
	}
	free(first);
	first = NULL;
}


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

// ***. Открытая адресация (линейное пробирование): в ячейке одно слово,
// при коллизии берём следующую свободную ячейку (h+1, h+2, ... по кругу).
// Слов не больше, чем ячеек: в dict4 19313 слов, поэтому 40009 и 20011.

static char** openTable = NULL;      // openTable[i] — слово или NULL
static unsigned long openSize = 0;   // число ячеек
static unsigned long openCount = 0;  // сколько слов уже лежит
static HashFunc openHash = NULL;

static void createOpen(unsigned long size, HashFunc func) {
	openSize = size;
	openHash = func;
	openCount = 0;
	openTable = (char**)calloc(openSize, sizeof(char*)); // все ячейки = NULL
}

// Найти ячейку для word: либо ту, где word уже лежит, либо первую пустую на его пути.
static unsigned long openFindSlot(const char* word) {
	unsigned long i = openHash(word) % openSize;
	while (openTable[i] != NULL && strcmp(openTable[i], word) != 0)
		i = (i + 1) % openSize;  // занято другим словом — шаг вперёд (по кругу)
	return i;
}

static void OpenInsert(char* word) {
	// одна ячейка всегда пустая, иначе поиск отсутствующего слова зациклится
	if (openCount + 1 >= openSize) {
		printf("Hash table is full (%lu cells), word \"%s\" skipped\n", openSize, word);
		return;
	}
	unsigned long i = openFindSlot(word);
	if (openTable[i] != NULL)
		return;                  // слово уже есть — множество не меняется
	openTable[i] = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy(openTable[i], word);
	openCount++;
}

static int OpenMember(char* word) {
	return openTable[openFindSlot(word)] != NULL;
}

static void OpenDestroy(void) {
	for (unsigned long i = 0; i < openSize; i++)
		free(openTable[i]);
	free(openTable);
	openTable = NULL;
	openCount = 0;
}

static void CreateOpen40k(const char* p) { (void)p; createOpen(40009, hashPoly31); }
static void CreateOpen20k(const char* p) { (void)p; createOpen(20011, hashPoly31); }

const DictOps DictHashOpen    = { "open",    "Хэш *** (открытая адресация, 40009 ячеек)", 1, CreateOpen40k, OpenInsert, OpenMember, OpenDestroy };
const DictOps DictHashOpen20k = { "open20k", "Хэш *** (открытая адресация, 20011 ячеек)", 1, CreateOpen20k, OpenInsert, OpenMember, OpenDestroy };
