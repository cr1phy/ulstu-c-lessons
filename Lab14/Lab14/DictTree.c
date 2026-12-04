//
// Реализация 2. Словарь на двоичном дереве поиска
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <stdlib.h>
#include "Dict.h"

struct NodeTree {
	char* word;
	struct NodeTree* left;   // слова, которые МЕНЬШЕ word (по strcmp)
	struct NodeTree* right;  // слова, которые БОЛЬШЕ word
};

static struct NodeTree* root = NULL;

/*
Почему циклы, а не рекурсия, как в лекции.
Словари dictNa.txt отсортированы по возрастанию, dictNb.txt — по убыванию.
Если вставлять в дерево слова по порядку, каждое следующее идёт вправо (или влево),
и дерево вырождается в «палку» высотой N (для dict3a — 9772 уровня, для dict4a — 19733).
Рекурсивная функция при этом вложится сама в себя N раз, и в Debug-сборке
стек (по умолчанию 1 МБ) переполнится — программа упадёт с Stack overflow.
Цикл делает те же шаги, но стек не расходует. Время работы при этом то же самое:
на сортированном словаре поиск всё равно будет O(N) — это и надо увидеть в отчёте.
*/

static void Create(const char* dictPath) {
	(void)dictPath;
	root = NULL;
}

static struct NodeTree* newNode(char* word) {
	struct NodeTree* node = (struct NodeTree*)malloc(sizeof(struct NodeTree));
	if (!node)
		return NULL;
	node->left = node->right = NULL;
	node->word = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy(node->word, word);
	return node;
}

// O(высота дерева): в среднем O(log N), на отсортированном входе O(N).
static void Insert(char* word) {
	// link — АДРЕС того указателя, в который надо записать новый узел.
	// Сначала это &root; потом &узел->left или &узел->right.
	// Так не нужно отдельно разбирать случай «дерево пустое».
	struct NodeTree** link = &root;

	while (*link != NULL) {
		int cmp = strcmp(word, (*link)->word);
		if (cmp == 0)
			return;                       // слово уже есть — множество не меняется
		else if (cmp < 0)
			link = &(*link)->left;        // word меньше — идём влево
		else
			link = &(*link)->right;       // word больше — идём вправо
	}
	*link = newNode(word);                // нашли пустое место — подвешиваем узел
}

// O(высота дерева)
static int Member(char* word) {
	struct NodeTree* p = root;
	while (p != NULL) {
		int cmp = strcmp(word, p->word);
		if (cmp == 0)
			return 1;
		p = (cmp < 0) ? p->left : p->right;
	}
	return 0;
}

// Удаление всех узлов без рекурсии, O(N).
// Пока у текущего узла есть левый сын — «поворачиваем» дерево вправо
// (левый сын поднимается наверх). Когда левого сына нет — узел можно удалить
// и перейти к правому. Каждый поворот уменьшает число левых связей,
// поэтому всего действий ~2N.
static void Destroy(void) {
	struct NodeTree* p = root;
	while (p != NULL) {
		if (p->left != NULL) {
			struct NodeTree* l = p->left;
			p->left = l->right;   // правое поддерево l становится левым у p
			l->right = p;         // p становится правым сыном l
			p = l;                // теперь «верхушка» — l
		}
		else {
			struct NodeTree* next = p->right;
			free(p->word);
			free(p);
			p = next;
		}
	}
	root = NULL;
}

const DictOps DictTree = { "tree", "Дерево", 1, Create, Insert, Member, Destroy };
