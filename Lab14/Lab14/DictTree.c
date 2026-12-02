#define _CRT_SECURE_NO_WARNINGS
#include "Dict.h"
#include <stdlib.h>
#include <string.h>

struct NodeTree {
	char* word;
	struct NodeTree* left;
	struct NodeTree* right;
};

struct NodeTree* root = NULL;

// 1) нода пустая, то O(1) - добавление в в корень
struct NodeTree* addElement(struct NodeTree* tree, char* word) {
	int cond;

	if (tree == NULL) {
		struct NodeTree* node = (struct NodeTree*)malloc(sizeof(struct NodeTree));
		if (!node)
			return;
		node->left = node->right = NULL;
		node->word = (char*)calloc(strlen(word) + 1, sizeof(char));
		strcpy(node->word, word);
	}
	else if (cond = (strcmp(tree->word, word) == 0)) {

	}
	else if (cond < 0) {
		tree->left = addElement(tree->left, word);
	}
	else {
		tree->right = addElement(tree->right, word);
	}

	return tree;
}

void clearTree(struct NodeTree* tree) {
	if (tree != NULL) {
		clearTree(tree->left);
		clearTree(tree->right);
		free(tree->word);
		free(tree);
	}
}

int containsElement(struct NodeTree* tree, char* word) {
	int cond;
	if (!tree)
		return 0;
	else if (cond = (strcmp(tree->word, word) == 0))
		return 1;
	else if (cond < 0)
		return containsElement(tree->left, word);
	else
		return containsElement(tree->right, word);
}

void Insert(char* word) {
	root = addElement(root, word);
}

int Member(char* word) {
	return containsElement(root, word);
}

void Create() {
	root = NULL;
}

void Destroy() {
	clearTree(root);
	root = NULL;
}