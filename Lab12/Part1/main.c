#include <stdio.h>
#include "functions.h"
#ifdef _WIN32
#include <Windows.h>
#endif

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

int main(void) {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    for (;;) {
        int item;
        printf("\n========== ЛР 12.1. Динамические массивы ==========\n");
        printf("1: 12.1.1 - Сортировка статического и динамического массивов\n");
        printf("2: 12.1.2 - Выделение четных элементов\n");
        printf("3: 12.1.3 - Нечетные элементы правее минимального (вариант 2)\n");
        printf("4: 12.1.4 - Обработка динамического массива (ввод: Enter для остановки)\n");
        printf("5: 12.1.5 - IntVector (тесты и ручное управление)\n");
        printf("11: 12.1.1.1 - Статический массив\n");
        printf("12: 12.1.1.2 - Динамический массив\n");
        printf("0: Выход\n");
        int result = readMenuInt(">>> ", &item);
        if (result < 0) break;
        if (result == 0) continue;

        switch (item) {
        case 0: return 0;
        case 1: L1211(); break;
        case 2: L1212(); break;
        case 3: L1213(); break;
        case 4: L1214(); break;
        case 5: L1215(); break;
        case 11: L12111(); break;
        case 12: L12112(); break;
        default: printf("Неизвестная команда.\n"); break;
        }
    }
    return 0;
}
