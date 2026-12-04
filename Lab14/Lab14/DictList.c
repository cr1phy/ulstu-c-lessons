//
// Реализация 1. Словарь на односвязном списке
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdlib.h>
#include "Dict.h"

struct Node {
	char* word;
	struct Node* next;
};

// static — переменная видна только в этом файле. Раньше и в DictList.c, и в DictTree.c
// был глобальный root, и при сборке вместе линкер выдавал «повторное определение».
static struct Node* root = NULL;

static void Create(const char* dictPath) {
	(void)dictPath; // параметр не нужен; (void) убирает предупреждение «не используется»
	root = NULL;
}

// O(1) — новый элемент просто становится новым началом списка.
// Проверки на повторы нет (как и в коде из лекции): повтор займёт лишний узел,
// но на ответ Member это не влияет.
static void Insert(char* word) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	if (!newNode)
		return;

	newNode->word = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy(newNode->word, word);

	newNode->next = root;
	root = newNode;
}

// O(N) — в худшем случае (слова нет) проходим весь список.
static int Member(char* word) {
	struct Node* ptr = root;
	while (ptr != NULL) {
		if (strcmp(ptr->word, word) == 0)
			return 1;
		ptr = ptr->next;
	}
	return 0;
}

// O(N)
static void Destroy(void) {
	while (root != NULL) {
		struct Node* delNode = root;
		root = root->next;

		free(delNode->word);
		free(delNode);
	}
}

// Единственное, что видно снаружи: «паспорт» реализации.
const DictOps DictList = { "list", "Список", 1, Create, Insert, Member, Destroy };
