#include "functions.h"
#include <stdio.h>
#include <stdlib.h>

struct Node* first = NULL;

void printList() {
	struct Node* ptr = first;
	while (ptr != NULL) {
		printf("(%d) -> ", ptr->value);
		ptr = ptr->next;
	}
	printf("NULL\n");
}

void addToHead(int value) {
	struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
	
	if (newNode == NULL) {
		fprintf(stderr, "Memory allocation failed\n");
		return;
	}
	newNode->value = value;
	newNode->next = first;

	first = newNode;
}

int deleteFromHead() {
	int value = first->value;
	struct Node* delNode = first;
	first = first->next;
	free(delNode);
	return value;
}

int contains(int value) {
	struct Node* ptr = first;
	while (ptr != NULL) {
		if (ptr->value == value) return 1;
		ptr = ptr->next;
	}
	return 0;
}

void clearList() {
	while (first != NULL) {
		struct Node* ptr = first;
		first = first->next;
		free(ptr);
	}
}

int sum() {
	int result = 0;
	struct Node* ptr = first;
	while (ptr != NULL) {
		result += ptr->value;
		ptr = ptr->next;
	}
	return result;
}

int evenCount() {
	int count = 0;
	struct Node* ptr = first;
	while (ptr != NULL) {
		count += (int)(ptr->value % 2 == 0);
		ptr = ptr->next;
	}
	return count;
}

void oddsX10() {
	struct Node* ptr = first;
	while (ptr != NULL) {
		if (ptr->value % 2 != 0)
			ptr->value *= 10;
		ptr = ptr->next;
	}
}

void elementIx100(int i) {
	struct Node* ptr = first;
	while (ptr != NULL) {
		if (i == 0) {
			ptr->value *= 100;
			break;
		}
		ptr = ptr->next;
		i--;
	}
}

void elementLeftIx10(int i) {
	struct Node* ptr = first;
	while (ptr != NULL) {
		if (i == 0) break;
		ptr->value *= 10;
		ptr = ptr->next;
		i--;
	}
}

void elementRightIx2(int i) {
	struct Node* ptr = first;
	int current = 0;
	while (ptr != NULL) {
		if (current > i)
			ptr->value *= 10;
		ptr = ptr->next;
		current++;
	}
}

void deleteElementI(int i) {
	if (first == NULL)
		return;

	if (i == 0) {
		deleteFromHead();
		return;
	}

	struct Node* prev = first;
	struct Node* current = first->next;
	int current_i = 1;

	while (current != NULL) {
		if (current_i == i) {
			struct Node* temp = current;
			prev->next = current->next;
			free(temp);
			return;
		}

		prev = current;
		current = current->next;
		current_i++;
	}
}

void reversePrintListInner(struct Node* ptr) {
	if (ptr != NULL) {
		reversePrintListInner(ptr->next);
		printf(" <- (%d)", ptr->value);
	}
	else {
		printf("NULL");
	}
}

int isAnyRepeated() {
	int result = 0;
	
	int i = 0, j = 0;
	struct Node* outer = first;
	while (outer != NULL) {
		struct Node* inner = first;
		while (inner != NULL) {
			if (result)
				break;

			if (i == j) {
				inner = inner->next;
				j++;
				continue;
			}

			if (outer->value == inner->value)
				result++;

			inner = inner->next;
			j++;
		}

		if (result)
			break;

		outer = outer->next;
		i++;
		j = 0;
	}

	return result;
}

void swapNeighboursIn(int i) {
	if (first == NULL)
		return;

	struct Node* prevPrev = NULL;
	struct Node* prev = first;
	struct Node* current = first->next;

	int current_i = 2;

	while (current != NULL) {
		if (current_i - 2 != i) {
			prevPrev = prev;
			prev = prev->next;
			current = current->next;

			current_i++;
			continue;
		}

		struct Node* temp = prev;
		temp->next = current->next;
		prev = current;
		current = temp;
		prev->next = current;
		if (prevPrev != NULL)
			prevPrev->next = prev;
		else
			first = prev;
	
		break;
	}
}

void swapTwo(int i, int j) {
	if (first == NULL || i < 0 || j < 0 || i == j)
		return;

	if (i > j) {
		swapTwo(j, i);
		return;
	}

	if (j - 1 == i) {
		swapNeighboursIn(i);
		return;
	}

	struct Node* ptr = first;
	int ci = 0, cj = 0;

	struct Node* prevOne = NULL;
	struct Node* one = NULL;
	struct Node* prevTwo = NULL;
	struct Node* two = NULL;

	while (ptr != NULL) {
		if (ci + 1 == i)
			prevOne = ptr;
		else if (ci == i)
			one = ptr;
		
		if (cj + 1 == j)
			prevTwo = ptr;
		else if (cj == j)
			two = ptr;
		
		ptr = ptr->next;
		ci++;
		cj++;
	}
	if (one == NULL || two == NULL)
		return;

	struct Node* temp = one;
	struct Node* oneNext = one->next;
	temp->next = two->next;
	one = two;
	two = temp;
	one->next = oneNext;
	if (prevOne != NULL)
		prevOne->next = one;
	else
		first = one;
	prevTwo->next = two;
}

void sortList() {
	if (first == NULL)
		return;

	int n = 0;

	struct Node* ptr = first;
	while (ptr != NULL) {
		ptr = ptr->next;
		n++;
	}

	for (int i = 0; i < n - 1; i++) {
		int current = i;
		while (current >= 0) {
			struct Node* prev = first;
			struct Node* curr = first->next;
			for (int j = 0; j < current; j++) {
				prev = prev->next;
				curr = curr->next;
			}
			if (prev->value > curr->value) {
				swapNeighboursIn(current);
				current--;
			}
			else
				break;
		}
	}
}

void reversePrint() {
	reversePrintListInner(first);
	printf("\n");
}

void L1221() {
    clearList();
	printList();

	addToHead(10);
	printList();

	addToHead(20);
	printList();

	addToHead(30);
	printList();

	int x1 = deleteFromHead();
	printf("x1 = %d\n", x1);
	printList();

	int x2 = deleteFromHead();
	printf("x2 = %d\n", x2);
	printList();

    clearList();
    printList();

	addToHead(400);
	addToHead(300);
	addToHead(200);
	addToHead(100);
	printList();

	printf("contains(100) = %d\n", contains(100));
	printf("contains(150) = %d\n", contains(150));
	printf("contains(200) = %d\n", contains(200));

	clearList();
	printList();

	printf("contains(100) = %d\n", contains(100));
	printf("contains(150) = %d\n", contains(150));
	printf("contains(200) = %d\n", contains(200));
}

void L1222() {
    clearList();

	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(9);
	printList();

	printf("sum = %d\n", sum());

	clearList();
	printList();
	printf("sum = %d\n", sum());
}

void L1223() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	printList();

	printf("even numbers = %d\n", evenCount());

	clearList();
	printList();
	printf("even numbers = %d\n", evenCount());
}

void L1224() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	printList();

	oddsX10();
	printList();

	clearList();
	printList();
}

void L1225() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	printList();

	elementIx100(0);
	printList();

	elementIx100(2);
	printList();

	elementIx100(0);
	printList();
}

void L1226() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	printList();

	elementLeftIx10(1);
	printList();

	elementLeftIx10(2);
	printList();

	elementLeftIx10(4);
	printList();
}

void L1227() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	printList();

	elementRightIx2(1);
	printList();

	elementRightIx2(2);
	printList();

	elementRightIx2(4);
	printList();
}

void L1228() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	addToHead(12);

	printList();

	deleteElementI(1);
	printList();

	deleteElementI(2);
	printList();

	deleteElementI(4);
	printList();
}

void L1229() {
	printList();
	reversePrint();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	addToHead(12);

	printList();
	reversePrint();
}

void L12210() {
	printList();
	printf("%s\n", ((isAnyRepeated()) ? "YES" : "NO"));

	addToHead(1);
	addToHead(3);
	addToHead(12);
	addToHead(8);
	addToHead(12);
	printList();
	printf("%s\n", ((isAnyRepeated()) ? "YES" : "NO"));

	clearList();
	addToHead(1);
	addToHead(3);
	addToHead(7);
	addToHead(8);
	addToHead(12);
	printList();
	printf("%s\n", ((isAnyRepeated()) ? "YES" : "NO"));
}

void L12211() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	addToHead(12);
	printList();

	swapNeighboursIn(0);
	printList();
	swapNeighboursIn(1);
	printList();
	swapNeighboursIn(2);
	printList();
	swapNeighboursIn(3);
	printList();
	swapNeighboursIn(4);
	printList();
}

void L12212() {
	printList();

	addToHead(1);
	addToHead(3);
	addToHead(6);
	addToHead(8);
	addToHead(12);
	printList();

	swapTwo(0, 2);
	printList();

	swapTwo(0, 4);
	printList();

	swapTwo(1, 3);
	printList();
	
	swapTwo(1, 2);
	printList();

	swapTwo(4, 0);
	printList();

	swapTwo(2, 2);
	printList();

	swapTwo(0, 10);
	printList();
}

void L12213() {
	printList();

	addToHead(12);
	addToHead(6);
	addToHead(7);
	addToHead(8);
	addToHead(10);
	printList();

	sortList();
	printList();
}