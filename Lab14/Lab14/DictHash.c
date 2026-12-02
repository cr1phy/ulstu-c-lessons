#include "Dict.h"
#include <string.h>

#define MAX_HASH 16384

struct Node* first[MAX_HASH];

unsigned int hash(char* word) {
	int num = 0;
	for (int i = 0; i < strlen(word); i++)
		num += 31 * ((unsigned)word[i]);
	return num % MAX_HASH;
}

void Insert(char* word) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	if (!newNode)
		return;

	int index = hash(word);

	newNode->next = first[index];
	newNode->word = (char*)calloc(strlen(word) + 1, sizeof(char));
	strcpy_s(newNode->word, strlen(word) * sizeof(char), word);
	first[index] = newNode;
}

int Member(char* word) {
	int index = hash(word);

	struct Node* ptr = first[index];
	while (ptr != NULL) {
		if (strcmp(ptr->word, word) == 0)
			return 1;
		ptr = ptr->next;
	}

	return 0;
}

void Create() {
	for (int i = 0; i < MAX_HASH; i++)
		first[i] = NULL;
}

void Destroy() {
	for (int i = 0; i < MAX_HASH; i++) {
		struct Node* ptr = first[i];
		while (ptr != NULL) {
			struct Node* delNode = ptr;
			ptr = ptr->next;
			free(delNode);
		}
	}
	Create();
}