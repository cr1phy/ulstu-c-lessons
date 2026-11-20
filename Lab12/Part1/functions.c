#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include "functions.h"

#define MAX_N 10

// Read one integer; on malformed input, discard the rest of the line.
static int readIntChecked(const char* prompt, int* value) {
    if (prompt != NULL) printf("%s", prompt);
    if (scanf_s("%d", value) == 1) return 1;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    printf("Ошибка ввода: требуется целое число.\n");
    return 0;
}

static int readArrayCount(int* n, int maxCount) {
    if (!readIntChecked("n=", n)) return 0;
    if (*n < 0 || *n > maxCount ||
        (size_t)*n > SIZE_MAX / sizeof(int)) {
        printf("Некорректный размер массива или переполнение размера памяти.\n");
        return 0;
    }
    return 1;
}

static int readArrayValues(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        if (!readIntChecked(NULL, &arr[i])) {
            printf("Ввод массива прерван на элементе %d.\n", i);
            return 0;
        }
    }
    return 1;
}

void L12111() {
    printf("<Task 1 static>\n");

    int arr[MAX_N];
    int n;

    // Static array has exactly MAX_N slots.
    if (!readArrayCount(&n, MAX_N)) return;
    if (!readArrayValues(arr, n)) return;

    // Вывод массива
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Сортировка массива
    for (int i = 1; i < n; i++) {
        int current = i;
        while (current > 0 && arr[current - 1] > arr[current]) {
            int temp = arr[current - 1];
            arr[current - 1] = arr[current];
            arr[current] = temp;
            current--;
        }
    }

    // Вывод массива
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    printf("</Task 1 static>\n");
}

void L12112() {
    printf("<Task 1 dynamic>\n");
    int n;
    int* arr;

    if (!readArrayCount(&n, INT_MAX)) return;

    // Empty arrays need no allocation.
    arr = n > 0 ? (int*)malloc((size_t)n * sizeof(int)) : NULL;
    if (n > 0 && arr == NULL) {
        fprintf(stderr, "Не удалось выделить память.\n");
        return;
    }
    if (!readArrayValues(arr, n)) {
        free(arr);
        return;
    }

    // Вывод массива
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Сортировка массива
    for (int i = 0; i < n - 1; i++) {
        int current = i;
        while (current >= 0 && arr[current] > arr[current + 1]) {
            int temp = arr[current + 1];
            arr[current + 1] = arr[current];
            arr[current] = temp;
            current--;
        }
    }

    // Вывод массива
    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Освобождение памяти
    free(arr);

    printf("</Task 1 dynamic>\n");
}

void L1211() {
    printf("<Lab work 12.1.1>\n");

    L12111();
    L12112();

    printf("</Lab work 12.1.1>\n");
}

void L1212() {
    printf("<Task 2>\n");

    int n;
    if (!readArrayCount(&n, INT_MAX)) return;

    int* arr = n > 0 ? (int*)malloc((size_t)n * sizeof(int)) : NULL;
    if (n > 0 && arr == NULL) {
        fprintf(stderr, "Не удалось выделить память.\n");
        return;
    }
    printf(">>> ");
    if (!readArrayValues(arr, n)) {
        free(arr);
        return;
    }

    int n2 = 0;
    for (int i = 0; i < n; i++)
        if (arr[i] % 2 == 0) n2++;

    int* arr2 = n2 > 0 ? (int*)malloc((size_t)n2 * sizeof(int)) : NULL;
    if (n2 > 0 && arr2 == NULL) {
        fprintf(stderr, "Не удалось выделить память для второго массива.\n");
        free(arr);
        return;
    }
    for (int i = 0, cur = 0; i < n; i++)
        if (arr[i] % 2 == 0)
            arr2[cur++] = arr[i];

    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Array 2: ");
    for (int i = 0; i < n2; i++) {
        printf("%d ", arr2[i]);
    }
    printf("\n");

    free(arr);
    free(arr2);

    printf("</Task 2>\n");
}

void L1213() {
    printf("<Task 3>\n");

    int n;
    if (!readArrayCount(&n, INT_MAX) || n == 0) {
        printf("Для этого задания нужен непустой массив.\n");
        return;
    }

    int min_i = 0, minimum = INT_MAX;
    int* arr = (int*)malloc((size_t)n * sizeof(int));
    if (arr == NULL) {
        fprintf(stderr, "Не удалось выделить память.\n");
        return;
    }
    // All reads must complete before the input is processed.
    if (!readArrayValues(arr, n)) {
        free(arr);
        return;
    }
    for (int i = 0; i < n; i++) {
        if (arr[i] < minimum) {
            min_i = i;
            minimum = arr[i];
        }
    }

    int* arr2 = (int*)malloc((size_t)n * sizeof(int));
    if (arr2 == NULL) {
        fprintf(stderr, "Не удалось выделить память для второго массива.\n");
        free(arr);
        return;
    }
    int n2 = 0;
    for (int i = min_i + 1; i < n; i++)
        if (arr[i] % 2 != 0)
            arr2[n2++] = arr[i];    

    printf("Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Array 2: ");
    for (int i = 0; i < n2; i++) {
        printf("%d ", arr2[i]);
    }   
    printf("\n");

    free(arr);
    free(arr2);

    printf("</Task 3>\n");
}

static void runIntVectorTests(void) {
    IntVector vec = NewIntVector(3);
    int result;

    // NewIntVector
    assert(vec.data != NULL);
    assert(vec.length == 3);
    assert(vec.capacity >= vec.length);
    assert(Get(vec, 0) == 0);
    printf("NewIntVector: OK\n");

    // PushBack
    PushBack(&vec, 10);
    PushBack(&vec, 20);
    PushBack(&vec, 30);

    assert(vec.length == 6);
    assert(vec.capacity >= vec.length);
    assert(Get(vec, 3) == 10);
    assert(Get(vec, 4) == 20);
    assert(Get(vec, 5) == 30);
    printf("PushBack: OK\n");

    // PopBack
    result = PopBack(&vec);
    assert(result == 30);
    assert(vec.length == 5);
    printf("PopBack: OK\n");

    // Insert
    result = Insert(&vec, 0, 100);
    assert(result == 1);
    assert(vec.length == 6);
    assert(Get(vec, 0) == 100);
    assert(Get(vec, 5) == 20);
    printf("Insert: OK\n");

    // Remove
    result = Remove(&vec, 0);
    assert(result == 1);
    assert(vec.length == 5);
    assert(Get(vec, 0) == 0);
    assert(Get(vec, 4) == 20);
    printf("Remove: OK\n");

    // Invalid indices
    result = Insert(&vec, -1, 50);
    assert(result == 0);

    result = Remove(&vec, 100);
    assert(result == 0);
    assert(vec.length == 5);
    printf("Invalid indices: OK\n");

    // Free
    FreeIntVector(&vec);
    assert(vec.data == NULL);
    assert(vec.length == 0);
    assert(vec.capacity == 0);
    printf("FreeIntVector: OK\n");

    // Empty vector and automatic expansion
    IntVector empty = NewIntVector(0);

    for (int i = 0; i < 1000; i++)
        PushBack(&empty, i);

    assert(empty.length == 1000);
    assert(empty.capacity >= empty.length);

    for (int i = 0; i < 1000; i++)
        assert(Get(empty, i) == i);

    FreeIntVector(&empty);
    printf("Stress test: OK\n");

    printf("\nAll tests passed!\n");
}

/* Interactive exercise for the vector; the original assert tests remain available. */
static int readVectorMenuNumber(const char* prompt, int* value) {
    printf("%s", prompt);
    int status = scanf_s("%d", value);
    if (status == 1) return 1;
    if (status == EOF) return -1;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    printf("Нужно ввести целое число.\n");
    return 0;
}

static void showIntVector(const IntVector* vec) {
    printf("length = %d, capacity = %d\n", vec->length, vec->capacity);
    printf("data: [");
    for (int i = 0; i < vec->length; ++i) {
        if (i != 0) printf(", ");
        printf("%d", vec->data[i]);
    }
    printf("]\n");
}

void L1215(void) {
    IntVector vec = NewIntVector(0);

    for (;;) {
        int command;
        printf("\n========== 12.1.5: IntVector ==========\n");
        printf("1: Запустить автоматические тесты\n");
        printf("2: Создать новый вектор\n");
        printf("3: PushBack - добавить в конец\n");
        printf("4: PopBack - убрать последний\n");
        printf("5: Insert - вставить по индексу\n");
        printf("6: Remove - удалить по индексу\n");
        printf("7: Get - получить элемент\n");
        printf("8: Показать вектор\n");
        printf("0: Назад\n");
        int status = readVectorMenuNumber(">>> ", &command);
        if (status < 0 || (status == 1 && command == 0)) break;
        if (status == 0) continue;

        int index, value;
        switch (command) {
        case 1:
            runIntVectorTests();
            break;
        case 2: {
            int length;
            if (readVectorMenuNumber("Начальная длина (0..10000): ", &length) != 1)
                break;
            if (length < 0 || length > 10000) {
                printf("Допустимая длина: 0..10000.\n");
                break;
            }
            IntVector newVec = NewIntVector(length);
            if (length > 0 && newVec.data == NULL) {
                printf("Не удалось выделить память.\n");
                break;
            }
            FreeIntVector(&vec);
            vec = newVec;
            printf("Вектор создан; элементы заполнены нулями.\n");
            showIntVector(&vec);
            break;
        }
        case 3:
            if (readVectorMenuNumber("Значение: ", &value) != 1) break;
            PushBack(&vec, value);
            showIntVector(&vec);
            break;
        case 4:
            if (vec.length == 0) {
                printf("Вектор пуст.\n");
                break;
            }
            printf("Удалённый элемент: %d\n", PopBack(&vec));
            showIntVector(&vec);
            break;
        case 5:
            if (readVectorMenuNumber("Индекс вставки: ", &index) != 1) break;
            if (readVectorMenuNumber("Значение: ", &value) != 1) break;
            if (!Insert(&vec, index, value))
                printf("Недопустимый индекс (0..%d).\n", vec.length);
            else
                showIntVector(&vec);
            break;
        case 6:
            if (readVectorMenuNumber("Индекс удаления: ", &index) != 1) break;
            if (!Remove(&vec, index))
                printf("Недопустимый индекс (0..%d).\n", vec.length - 1);
            else
                showIntVector(&vec);
            break;
        case 7:
            if (readVectorMenuNumber("Индекс: ", &index) != 1) break;
            if (index < 0 || index >= vec.length) {
                printf("Недопустимый индекс (0..%d).\n", vec.length - 1);
                break;
            }
            printf("data[%d] = %d\n", index, Get(vec, index));
            break;
        case 8:
            showIntVector(&vec);
            break;
        default:
            printf("Неизвестная команда.\n");
        }
    }
    FreeIntVector(&vec);
}
