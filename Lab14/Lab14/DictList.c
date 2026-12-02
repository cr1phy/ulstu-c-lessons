#define _CRT_SECURE_NO_WARNINGS
#include "Dict.h"
#include <string.h>
#include <stdlib.h>

struct Node* root = NULL;

// O(1), так как просто заменяет корень на "новый" корент
void Insert(char* word) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	if (!newNode)
		return;

	newNode->next = root;
	newNode->word = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy(newNode->word, word);

	root = newNode;
}

// O(n) в худшем случае - нужно пройтись от корня до конечного.
int Member(char* word) {
	struct Node* ptr = root;
	while (ptr != NULL) {
		if (strcmp(ptr->word, word) == 0)
			return 1;
		ptr = ptr->next;
	}
	return 0;
}

void Create() {
	root = NULL;
}

// O(n) 
void Destroy() {
	while (root != NULL) {
		struct Node* delNode = root;
		root = root->next;

		free(delNode->word);
		free(delNode);
	}
}