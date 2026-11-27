#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <time.h>
#include <stdio.h>
#include "SortString.h"

#define DICT_DIR "D:\\Solutions\\C-Lessons\\Lab13\\Ext\\"

// Сколько секунд минимум крутить одну сортировку.
// Маленькие словари сортируются за микросекунды, поэтому сортировка
// повторяется, пока не наберётся MIN_TIME, а время делится на число повторов.
#define MIN_TIME 0.5

// 1 - проверять ArraysAreEqual() (медленно, O(n^2): на dict4 - секунды на каждый метод)
// 0 - проверять только isSortedStrings()
#define CHECK_EQUAL 1

#define COUNT_SORTS 5
#define COUNT_FILES 5

const char* sortNames[COUNT_SORTS] = { "Selection", "Bubble", "Insert", "Merge", "Qsort" };
void (*sorts[COUNT_SORTS])() = {
    SelectionSortStrings, BubbleSortStrings, InsertSortStrings, MergeSortStrings, QuickSortStrings
};

// Можно дописать "dict0a.txt", "dict0b.txt" и т.д. - тогда увеличь COUNT_FILES
const char* fileNames[COUNT_FILES] = { "dict0b.txt", "dict1b.txt", "dict2b.txt", "dict3b.txt", "dict4b.txt" };

// Результаты: время одной сортировки в секундах (-1 - сортировка не прошла проверку)
double results[COUNT_SORTS][COUNT_FILES];
int wordCounts[COUNT_FILES];

// Проверка корректности: один раз, ВНЕ замера времени
int check(void (*sort)(void)) {
    fillArrayStrings();
    sort();
    if (!isSortedStrings())
        return 0;
#if CHECK_EQUAL
    if (!ArraysAreEqual())
        return 0;
#endif
    return 1;
}

// Замер: повторяем fill + sort, пока не пройдёт MIN_TIME секунд
double measure(void (*sort)(void)) {
    long repeats = 0;
    clock_t start = clock();
    clock_t now;
    do {
        fillArrayStrings();
        sort();
        repeats++;
        now = clock();
    } while ((double)(now - start) / CLOCKS_PER_SEC < MIN_TIME);

    return (double)(now - start) / CLOCKS_PER_SEC / repeats;
}

int main(void) {
    char path[512];

    for (int f = 0; f < COUNT_FILES; f++) {
        strcpy(path, DICT_DIR);
        strcat(path, fileNames[f]);

        n = 0;  // LoadWords дописывает в конец массива, поэтому обнуляем
        if (!LoadWords(path)) {
            for (int s = 0; s < COUNT_SORTS; s++)
                results[s][f] = -1;
            wordCounts[f] = 0;
            continue;
        }
        wordCounts[f] = n;
        printf("%s: %d words\n", fileNames[f], n);

        for (int s = 0; s < COUNT_SORTS; s++) {
            if (!check(sorts[s])) {
                printf("  %-10s FAILED check!\n", sortNames[s]);
                results[s][f] = -1;
                continue;
            }
            results[s][f] = measure(sorts[s]);
            printf("  %-10s %.9f sec\n", sortNames[s], results[s][f]);
        }
    }

    // Итоговая таблица, как на слайде 114
    printf("\nTime per one sort, sec\n");
    printf("%-10s", "");
    for (int f = 0; f < COUNT_FILES; f++)
        printf(" %14s", fileNames[f]);
    printf("\n%-10s", "words");
    for (int f = 0; f < COUNT_FILES; f++)
        printf(" %14d", wordCounts[f]);
    printf("\n");

    for (int s = 0; s < COUNT_SORTS; s++) {
        printf("%-10s", sortNames[s]);
        for (int f = 0; f < COUNT_FILES; f++) {
            if (results[s][f] < 0)
                printf(" %14s", "-");
            else
                printf(" %14.9f", results[s][f]);
        }
        printf("\n");
    }

    return 0;
}