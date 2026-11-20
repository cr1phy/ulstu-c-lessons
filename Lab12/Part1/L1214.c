#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <Windows.h>
#endif
#include <errno.h>
#include <ctype.h>
#include <stdint.h>
#include <limits.h>
#include "functions.h"

void clearInputLine(void) {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}
}

// Проверка результата scanf_s не позволяет использовать неинициализированные данные.
int readNumber(int* value) {
	if (scanf_s("%d", value) == 1) return 1;
	clearInputLine();
	printf("Ошибка ввода: требуется целое число.\n");
	return 0;
}

// Не допускаем переполнение int при умножении.
void multiplyElement(int* arr, int n, int index, int factor) {
	if (index < 0 || index >= n) return;
	long long result = (long long)arr[index] * factor;
	if (result < INT_MIN || result > INT_MAX) {
		printf("Переполнение int при умножении элемента с индексом %d.\n", index);
		return;
	}
	arr[index] = (int)result;
}

void printElements(const int* arr, int n) {
	for (int i = 0; i < n; i++) {
		printf("%d ", arr[i]);
	}
}

static int ensureCapacity(int** arr, int* cap, int need);

void keyboardInput(int** arr, int* n, int* cap) {
    int requested;
    printf("Количество вводимых чисел?\n>>> ");
    if (!readNumber(&requested)) return;
    if (requested < 0) {
        printf("Количество не может быть отрицательным.\n");
        return;
    }

    // scanf_s used above leaves a newline. Consume it before using fgets.
    clearInputLine();
    *n = 0;
    printf("Введите до %d целых чисел (можно несколько через пробел).\n", requested);
    printf("Для досрочного завершения нажмите Enter на пустой строке.\n");

    char line[4096];
    while (*n < requested) {
        printf(">>> ");
        if (fgets(line, sizeof(line), stdin) == NULL) break;

        // A line longer than the buffer must not be parsed in pieces.
        size_t size = 0;
        while (line[size] != '\0') size++;
        if (size > 0 && line[size - 1] != '\n' && !feof(stdin)) {
            int ch = getchar();
            if (ch != '\n' && ch != EOF) clearInputLine();
            printf("Слишком длинная строка; ввод завершён.\n");
            break;
        }

        char* cursor = line;
        while (isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;

        // Parse all integers on this line, but never exceed requested count.
        while (*cursor != '\0' && *n < requested) {
            errno = 0;
            char* end;
            long value = strtol(cursor, &end, 10);
            if (cursor == end || errno == ERANGE || value < INT_MIN || value > INT_MAX ||
                (*end != '\0' && !isspace((unsigned char)*end))) {
                printf("Ошибка ввода: требуется целое число; ввод завершён.\n");
                return;
            }
            if (!ensureCapacity(arr, cap, *n + 1)) {
                printf("Не удалось увеличить массив; ввод завершён.\n");
                return;
            }
            (*arr)[*n] = (int)value;
            (*n)++;
            cursor = end;
            while (isspace((unsigned char)*cursor)) cursor++;
        }
    }
    printf("Введено элементов: %d.\n", *n);
}

void oddsX10(int* arr, int n) {
	for (int i = 0; i < n; i++) {
		if (arr[i] % 2 != 0) {
			multiplyElement(arr, n, i, 10);
		}
	}
}

int findMin(const int* arr, int n) {
	if (n == 0) return 0;
	int result = arr[0];
	for (int i = 1; i < n; i++) {
		if (arr[i] < result)
			result = arr[i];
	}
	return result;
}

int countBigger10(const int* arr, int n) {
	int result = 0;
	for (int i = 0; i < n; i++) {
		if (arr[i] > 10) result++;
	}
	return result;
}

int findLastEven(const int* arr, int n) {
	for (int x = n - 1; x >= 0; x--) {
		if (arr[x] % 2 == 0) return x;
	}
	return -1;
}

int findIndexMin(const int* arr, int n) {
	if (n == 0) return -1;
	int index = 0;
	for (int i = index; i < n; i++) {
		if (arr[i] < arr[index]) index = i;
	}
	return index;
}

int findIndexMax(const int* arr, int n) {
	if (n == 0) return -1;
	int index = 0;
	for (int i = index; i < n; i++) {
		if (arr[i] > arr[index]) index = i;
	}
	return index;
}

int findFirstEven(const int* arr, int n) {
	for (int i = 0; i < n; i++) {
		if (arr[i] % 2 == 0) return i;
	}
	return -1;
}

void deleteElement(int* arr, int* n, int index) {
	if (0 <= index && index < (*n)) {
		for (int i = index; (i + 1) < (*n); i++) {
			arr[i] = arr[i + 1];
		}
		(*n)--;
	}
	else {
		printf("индекс не в диапазоне [0; n)\n");
	}
}

static int ensureCapacity(int** arr, int* cap, int need) {
    if (need < 0) return 0;
    if (need <= *cap) return 1;
    int newCap = *cap > 0 ? *cap : 1;
    while (newCap < need) {
        if (newCap > INT_MAX / 2) {
            newCap = need;
            break;
        }
        newCap *= 2;
    }
    if ((size_t)newCap > SIZE_MAX / sizeof(int)) return 0;
    int* temp = (int*)realloc(*arr, (size_t)newCap * sizeof(int));
    if (temp == NULL) return 0;
    *arr = temp;
    *cap = newCap;
    return 1;
}

void insertElement(int** arr, int* n, int* cap, int index, int value) {
	if (index < 0 || index > *n) {
		printf("индекс не в диапазоне [0; n]\n");
		return;
	}
    if (*n == INT_MAX || !ensureCapacity(arr, cap, *n + 1)) {
        printf("Недостаточно памяти для вставки.\n");
        return;
    }
	for (int i = *n; i > index; i--) {
		(*arr)[i] = (*arr)[i - 1];
	}
	(*arr)[index] = value;
	(*n)++;
}

double arrayAverage(const int* arr, int n) {
	double summ = 0.0;
	for (int i = 0; i < n; i++) {
		summ += arr[i];
	}
	return n > 0 ? summ / n : 0.0;
}

void L1214(void) {
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif

	int* arr;
	int len = 0;
	int cap = 1;

	arr = (int*)malloc(cap * sizeof(int));
	if (arr == NULL) return;

	int item = 0;
	do {
		printf("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n\n");
		if (len == 0)
			printf("Массив пуст\n");
		else {
			printf("Длина: %d\nСодержимое массива: < ", len);
			printElements(arr, len);
			printf(">\n");
		}
		printf("\nВыберите нужную вам операцию:\n");
		printf("1: Ввести с клавиатуры массив\n");
		printf("2: x10 для всех нечетных элементов\n");
		printf("3: Найти минимальный элемент\n");
		printf("4: Сколько элементов > 10\n");
		printf("5: x2 для последнего четного\n");
		printf("6: Сколько чётных левее минимального\n");
		printf("7: x10 для нечётных правее минимального\n");
		printf("8: Поменять местами минимальный и максимальный\n");
		printf("9: Все четные элементы массива умножить на -1\n");
		printf("10: Все элементы массива, имеющие значения меньше 4 заменить на 4\n");
		printf("11: Все нечетные элементы заменить на 1\n");
		printf("12: Все элементы стоящие между максимальным и минимальным увеличить в 10 раз\n");
		printf("13: Все элементы между первым и последним четным увеличить в 100 раз\n");
		printf("\n");
		printf("21: Удалить заданный элемент\n");
		printf("22: Вставить элемент в заданное место\n");
		printf("23: Удалить минимальный элемент\n");
		printf("24: Перед минимальным элементом вставить 0\n");
		printf("25: Удалить все четные элементы\n");
		printf("26: Продублировать все четные элементы\n");
		printf("27: Добавить в начало элемент, равный минимальному\n");
		printf("28: Удалить из массива все элементы, значение которых меньше 4\n");
		printf("29: Удалить последний из четных элементов\n");
		printf("30: Удалить четные элементы, имеющие значение больше среднего арифметического всех элементов массива\n");
		printf("31: Удалить цепочки из четных элементов, состоящие менее чем из трех элементов\n");
		printf("\n");
		printf("0: Вернуться в главное меню\n");
		printf(">>> ");
		int read = scanf_s("%d", &item);
		if (read == EOF) break;
		if (read != 1) {
			clearInputLine();
			printf("Неизвестная команда: введите число из меню.\n");
			continue;
		}
		// Операции с минимумом, максимумом и средним требуют непустой массив.
		if (len == 0 && (item == 3 || item == 6 || item == 7 || item == 8 ||
			item == 12 || item == 23 || item == 24 || item == 27 || item == 30)) {
			printf("Массив пуст: сначала введите элементы.\n");
			continue;
		}

		switch (item) {
		case 1:
			keyboardInput(&arr, &len, &cap);
			break;
		case 2:
			oddsX10(arr, len);
			break;
		case 3:
		{
			int min = findMin(arr, len);
			printf("min = %d\n", min);
		}
		break;
		case 4:
		{
			int count = countBigger10(arr, len);
			printf("Элементы > 10: %d\n", count);
		}
		break;
		case 5:
		{
			int index = findLastEven(arr, len);
			if (index >= 0) multiplyElement(arr, len, index, 2);
			else printf("Не найдено четных элементов\n");
		}
		break;
		case 6:
		{
			int index = findIndexMin(arr, len);
			printf("Индекс минимального элемента = %d\n", index);

			int cnt = 0;
			for (int i = 0; i < index; i++) {
				if (arr[i] % 2 == 0) cnt++;
			}
			printf("Левее минимального %d четных элементов\n", cnt);
		}
		break;
		case 7:
		{
			int index = findIndexMin(arr, len);
			printf("Индекс минимального элемента = %d\n", index);

			for (int i = index + 1; i < len; i++) {
				if (arr[i] % 2 != 0) multiplyElement(arr, len, i, 10);
			}
		}
		break;
		case 8:
		{
			int indexMin = findIndexMin(arr, len);
			printf("Индекс минимального элемента = %d\n", indexMin);
			int indexMax = findIndexMax(arr, len);
			printf("Индекс максимального элемента = %d\n", indexMax);

			int tmp = arr[indexMin];
			arr[indexMin] = arr[indexMax];
			arr[indexMax] = tmp;
		}
		break;
		case 9:
		{
			for (int i = 0; i < len; i++) {
				if (arr[i] % 2 == 0) multiplyElement(arr, len, i, -1);
			}
		}
		break;
		case 10:
		{
			for (int i = 0; i < len; i++) {
				if (arr[i] < 4) arr[i] = 4;
			}
		}
		break;
		case 11:
		{
			for (int i = 0; i < len; i++) {
				if (arr[i] % 2 != 0) arr[i] = 1;
			}
		}
		break;
		case 12:
		{
			int indexMin = findIndexMin(arr, len);
			printf("Индекс минимального элемента = %d\n", indexMin);
			int indexMax = findIndexMax(arr, len);
			printf("Индекс максимального элемента = %d\n", indexMax);

			int left = indexMin < indexMax ? indexMin : indexMax;
			int right = indexMin > indexMax ? indexMin : indexMax;
			for (int i = left + 1; i < right; i++) {
				multiplyElement(arr, len, i, 10);
			}
		}
		break;
		case 13:
		{
			int firstEven = findFirstEven(arr, len);
			int lastEven = findLastEven(arr, len);
			if (firstEven == -1) {
				printf("Чётные не найдены.\n");
			}
			else {
				for (int i = firstEven + 1; i < lastEven; i++) {
					multiplyElement(arr, len, i, 100);
				}
			}
		}
		break;
		case 21:
		{
			printf("Индекс удаляемого элемента = ");
			int index;
			if (readNumber(&index)) deleteElement(arr, &len, index);
		}
		break;
		case 22:
		{
			printf("Перед каким элементом нужно вставить новый? Индекс = ");
			int index;
			if (!readNumber(&index)) break;

			printf("Значение, которое нужно вставить = ");
			int value;
			if (!readNumber(&value)) break;

			insertElement(&arr, &len, &cap, index, value);
		}
		break;
		case 23:
		{
			int index = findIndexMin(arr, len);
			deleteElement(arr, &len, index);
		}
		break;
		case 24:
		{
			int indexMin = findIndexMin(arr, len);
			printf("Индекс минимального элемента = %d\n", indexMin);

			insertElement(&arr, &len, &cap, indexMin, 0);
		}
		break;
		case 25:
		{
			int i = 0;
			while (i < len) {
				if (arr[i] % 2 == 0) {
					deleteElement(arr, &len, i);
					i--;
				}
				i++;
			}
		}
		break;
		case 26:
		{
			int evenCount = 0;
			for (int j = 0; j < len; j++)
				if (arr[j] % 2 == 0) evenCount++;
            if (evenCount > INT_MAX - len ||
                !ensureCapacity(&arr, &cap, len + evenCount)) {
                printf("Недостаточно памяти для дублирования.\n");
                break;
            }
			int i = 0;
			while (i < len) {
				if (arr[i] % 2 == 0) {
					insertElement(&arr, &len, &cap, i, arr[i]);
					i++;
				}
				i++;
			}
		}
		break;
		case 27:
		{
			int minimal = findMin(arr, len);
			insertElement(&arr, &len, &cap, 0, minimal);
		}
		break;
		case 28:
		{
			int i = 0;
			while (i < len) {
				if (arr[i] < 4) {
					deleteElement(arr, &len, i);
					i--;
				}
				i++;
			}
		}
		break;
		case 29:
		{
			int i = findLastEven(arr, len);
			if (i == -1) {
				printf("Чётных нет!\n");
			}
			else {
				deleteElement(arr, &len, i);
			}
		}
		break;
		case 30:
		{
			double avg = arrayAverage(arr, len);
			printf("Среднее арифметическое массива = %.2lf", avg);

			int j = 0;
			while (j < len) {
				if (arr[j] % 2 == 0 && arr[j] > avg) {
					deleteElement(arr, &len, j);
					j--;
				}
				j++;
			}
		}
		break;
		case 31:
		{
			int write = 0;
			int i = 0;
			while (i < len) {
				if (arr[i] % 2 != 0) {
					arr[write++] = arr[i++];
					continue;
				}
				int start = i;
				while (i < len && arr[i] % 2 == 0) i++;
				// Оставляем только цепочки длиной три и более.
				if (i - start >= 3) {
					for (int j = start; j < i; j++) arr[write++] = arr[j];
				}
			}
			len = write;
		}
		break;
		}
	} while (item != 0);

	free(arr);
	return;
}
