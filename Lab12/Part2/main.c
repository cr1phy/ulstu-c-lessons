#include <stdio.h>
#include "functions.h"
#include <Windows.h>

static int readMenuInt(const char* prompt, int* value) {
    printf("%s", prompt);
    int result = scanf_s("%d", value);
    if (result == 1) return 1;
    if (result == EOF) return -1;
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    printf("Ошибка ввода: требуется целое число.\n");
    return 0;
}

static int listLength(void) {
    int length = 0;
    for (struct Node* ptr = first; ptr != NULL; ptr = ptr->next)
        length++;
    return length;
}

static int readIndex(const char* prompt, int* index) {
    int result = readMenuInt(prompt, index);
    if (result != 1) return 0;
    if (*index < 0 || *index >= listLength()) {
        printf("Индекс вне границ списка.\n");
        return 0;
    }
    return 1;
}

int main(void) {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    while (1) {
        int item, value, i, j;
        printf("\n========== ЛР 12.2. Односвязанный список ==========\n");
        printf("Список: ");
        printList();
        printf("1: Добавить элемент в голову\n");
        printf("2: Вывести список\n");
        printf("3: Удалить элемент из головы\n");
        printf("4: Проверить наличие элемента\n");
        printf("5: Очистить список\n");
        printf("6: 12.2.2 - Сумма элементов\n");
        printf("7: 12.2.3 - Количество четных элементов\n");
        printf("8: 12.2.4 - Все нечетные увеличить в 10 раз\n");
        printf("9: 12.2.5 - i-й элемент увеличить в 100 раз\n");
        printf("10: 12.2.6 - Элементы левее i-го увеличить в 10 раз\n");
        printf("11: 12.2.7 - Элементы правее i-го увеличить в 10 раз\n");
        printf("12: 12.2.8 - Удалить i-й элемент\n");
        printf("13: 12.2.9 - Вывести список в обратную сторону\n");
        printf("14: 12.2.10 - Проверить наличие повторений\n");
        printf("15: 12.2.11 - Поменять местами соседние узлы i и i+1\n");
        printf("16: 12.2.12 - Поменять местами узлы i и j\n");
        printf("17: 12.2.13 - Сортировка по возрастанию\n");
        printf("0: Выход\n");
        int result = readMenuInt(">>> ", &item);
        if (result < 0) break;
        if (result == 0) continue;
        if (item == 0 || item == -1) break;

        switch (item) {
        case 1:
            if (readMenuInt("Значение = ", &value) == 1)
                addToHead(value);
            break;
        case 2:
            printList();
            break;
        case 3:
            if (first == NULL) printf("Список пуст.\n");
            else printf("Удалено: %d\n", deleteFromHead());
            break;
        case 4:
            if (readMenuInt("Значение = ", &value) == 1)
                printf("%s\n", contains(value) ? "YES" : "NO");
            break;
        case 5: clearList(); break;
        case 6: printf("sum = %d\n", sum()); break;
        case 7: printf("even numbers = %d\n", evenCount()); break;
        case 8: oddsX10(); break;
        case 9:
            if (readIndex("i = ", &i)) elementIx100(i);
            break;
        case 10:
            if (readIndex("i = ", &i)) elementLeftIx10(i);
            break;
        case 11:
            if (readIndex("i = ", &i)) elementRightIx2(i);
            break;
        case 12:
            if (readIndex("i = ", &i)) deleteElementI(i);
            break;
        case 13: reversePrint(); break;
        case 14: printf("%s\n", isAnyRepeated() ? "YES" : "NO"); break;
        case 15:
            if (readIndex("i = ", &i)) {
                if (i >= listLength() - 1) printf("Нет следующего узла.\n");
                else swapNeighboursIn(i);
            }
            break;
        case 16:
            if (readIndex("i = ", &i) && readIndex("j = ", &j))
                swapTwo(i, j);
            break;
        case 17: sortList(); break;
        default: printf("Неизвестная команда.\n"); break;
        }
    }
    clearList();
    return 0;
}
