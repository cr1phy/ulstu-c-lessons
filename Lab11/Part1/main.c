#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>
#include <Windows.h>

#define MAX_N 16
#define MAX_M 64

int arr[MAX_N][MAX_M] = {
	{ 0,  1, 222,  3},
	{10, 11,  12, 13},
	{20, 21,  22, 23}
};
int n = 3;
int m = 4;

static char text_path[1024];
static char binary_path[1024];

// Ввод с проверкой: некорректный ввод не должен оставлять меню в бесконечном цикле.
static int read_int(int* value) {
    if (scanf_s("%d", value) == 1)
        return 1;

    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    printf("Ожидалось целое число.\n");
    return 0;
}

// 11.1.2
static void fill() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			arr[i][j] = i * 10 + j;
}

// 11.1.2
static void zerofill() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			arr[i][j] = 0;
}

static void randfill(void) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            arr[i][j] = rand();
}

// 11.1.3
static void oddsupto10(void) {
    int skipped = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (arr[i][j] % 2 != 0) {
                long long result = (long long)arr[i][j] * 10;
                if (result < INT_MIN || result > INT_MAX)
                    skipped++;
                else
                    arr[i][j] = (int)result;
            }
        }
    }
    if (skipped)
        printf("Пропущено элементов из-за переполнения: %d\n", skipped);
}

// 11.1.4
static void tensdownto10() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (arr[i][j] % 10 == 0)
				arr[i][j] /= 10;
}

// 11.1.5
static void input_array(void) {
    int temp_n, temp_m;
    int temp[MAX_N][MAX_M] = { 0 };

    printf("Сколько строк?\n>>> ");
    if (!read_int(&temp_n))
        return;
    if (temp_n <= 0 || temp_n > MAX_N) {
        printf("Некорректное количество строк (1..%d)!\n", MAX_N);
        return;
    }

    printf("Сколько чисел в строке?\n>>> ");
    if (!read_int(&temp_m))
        return;
    if (temp_m <= 0 || temp_m > MAX_M) {
        printf("Некорректное количество чисел в строке (1..%d)!\n", MAX_M);
        return;
    }

    for (int i = 0; i < temp_n; i++) {
        printf("Строка %d >>> ", i + 1);
        for (int j = 0; j < temp_m; j++) {
            if (!read_int(&temp[i][j])) {
                printf("Ввод массива прерван, прежние данные сохранены.\n");
                return;
            }
        }
    }
    memcpy(arr, temp, sizeof(arr));
    n = temp_n;
    m = temp_m;
}

// 11.1.6
static void save_array(void) {
    FILE* fout = fopen(text_path, "wt");
    if (!fout) {
        printf("Не удалось открыть текстовый файл для записи.\n");
        return;
    }

    int ok = fprintf(fout, "%d\n%d\n", n, m) >= 0;
    for (int i = 0; ok && i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (fprintf(fout, "%d ", arr[i][j]) < 0) {
                ok = 0;
                break;
            }
        }
        if (ok && fprintf(fout, "\n") < 0)
            ok = 0;
    }
    if (fclose(fout) != 0)
        ok = 0;
    printf(ok ? "Массив сохранён в текстовый файл.\n" : "Ошибка записи текстового файла.\n");
}

// 11.1.6
static void load_array(void) {
    FILE* fin = fopen(text_path, "rt");
    if (!fin) {
        printf("Текстовый файл не найден.\n");
        return;
    }

    int temp_n, temp_m;
    int temp[MAX_N][MAX_M] = { 0 };
    int ok = fscanf_s(fin, "%d%d", &temp_n, &temp_m) == 2;
    if (ok && (temp_n <= 0 || temp_n > MAX_N || temp_m <= 0 || temp_m > MAX_M))
        ok = 0;

    if (ok) {
        for (int i = 0; ok && i < temp_n; i++)
            for (int j = 0; j < temp_m; j++)
                if (fscanf_s(fin, "%d", &temp[i][j]) != 1) {
                    ok = 0;
                    break;
                }
    }
    fclose(fin);

    if (!ok) {
        printf("Некорректный или неполный текстовый файл. Массив не изменён.\n");
        return;
    }
    memcpy(arr, temp, sizeof(arr));
    n = temp_n;
    m = temp_m;
    printf("Массив загружен из текстового файла.\n");
}

// 11.1.7
static void binsave_array(void) {
    FILE* fout = fopen(binary_path, "wb");
    if (!fout) {
        printf("Не удалось открыть двоичный файл для записи.\n");
        return;
    }

    int ok = fwrite(&n, sizeof(n), 1, fout) == 1
        && fwrite(&m, sizeof(m), 1, fout) == 1
        && fwrite(arr, sizeof(arr), 1, fout) == 1;
    if (fclose(fout) != 0)
        ok = 0;
    printf(ok ? "Массив сохранён в двоичный файл.\n" : "Ошибка записи двоичного файла.\n");
}

// 11.1.7
static void binload_array(void) {
    FILE* fin = fopen(binary_path, "rb");
    if (!fin) {
        printf("Двоичный файл не найден.\n");
        return;
    }

    int temp_n, temp_m;
    int temp[MAX_N][MAX_M];
    int ok = fread(&temp_n, sizeof(temp_n), 1, fin) == 1
        && fread(&temp_m, sizeof(temp_m), 1, fin) == 1;
    if (ok && (temp_n <= 0 || temp_n > MAX_N || temp_m <= 0 || temp_m > MAX_M))
        ok = 0;
    if (ok && fread(temp, sizeof(temp), 1, fin) != 1)
        ok = 0;
    fclose(fin);

    if (!ok) {
        printf("Некорректный или неполный двоичный файл. Массив не изменён.\n");
        return;
    }
    memcpy(arr, temp, sizeof(arr));
    n = temp_n;
    m = temp_m;
    printf("Массив загружен из двоичного файла.\n");
}

static void delete_row_inner(int x) {
    if (x < 0 || x >= n)
        return;

    for (int i = x; i < n - 1; i++)
        memcpy(arr[i], arr[i + 1], sizeof(arr[i]));
    n--;
    memset(arr[n], 0, sizeof(arr[n]));
}

// 11.1.8
static void delete_row(void) {
    int x;
    printf("Индекс строки (от 0 до %d)?\n>>> ", n - 1);
    if (!read_int(&x))
        return;
    if (x < 0 || x >= n) {
        printf("Некорректный индекс строки!\n");
        return;
    }
    delete_row_inner(x);
}

// 11.1.9
static void duplicate_column(void) {
    int y;
    printf("Индекс столбца (от 0 до %d)?\n>>> ", m - 1);
    if (!read_int(&y))
        return;
    if (y < 0 || y >= m) {
        printf("Некорректный индекс столбца!\n");
        return;
    }
    if (m >= MAX_M) {
        printf("Нельзя добавить столбец: достигнут предел %d.\n", MAX_M);
        return;
    }

    for (int i = 0; i < n; i++)
        for (int j = m; j > y + 1; j--)
            arr[i][j] = arr[i][j - 1];

    for (int i = 0; i < n; i++)
        arr[i][y + 1] = arr[i][y];
    m++;
}

// 11.1.10
static void A2(void) {
    if (n == 0 || m == 0) {
        printf("Массив пуст.\n");
        return;
    }

    int minimum = arr[0][0], maximum = arr[0][0];
    int min_pos = 0, max_pos = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int pos = i * m + j;
            if (arr[i][j] < minimum) {
                minimum = arr[i][j];
                min_pos = pos;
            }
            if (arr[i][j] > maximum) {
                maximum = arr[i][j];
                max_pos = pos;
            }
        }
    }

    // «Между» означает порядок обхода массива по строкам;
    // сами минимальный и максимальный элементы сохраняются.
    int first = min_pos < max_pos ? min_pos : max_pos;
    int last = min_pos > max_pos ? min_pos : max_pos;
    int average = (int)(((long long)minimum + maximum) / 2);
    for (int pos = first + 1; pos < last; pos++)
        arr[pos / m][pos % m] = average;
}

// 11.1.11
static void B2(void) {
    int deletions[MAX_N];
    int len = 0;
    int diagonal = n < m ? n : m;

    for (int i = 0; i < diagonal; i++)
        if (arr[i][i] % 2 == 0)
            deletions[len++] = i;

    for (int j = 0; j < len; j++)
        delete_row_inner(deletions[j] - j);
}

static void print_array() {
	printf("Текущий массив:\n");
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++)
			printf("%5d ", arr[i][j]);
		printf("\n");
	}
}

static void menu() {
	printf("Выберите нужную вам операцию:\n");
	printf(" 1: заполнить значениями і * 10 + j\n");
	printf(" 2: заполнить нулями\n");
	printf(" 3: заполнить случайными значениями\n");
	printf(" 4: все нечетные увеличить в 10 раз\n");
	printf(" 5: все кратные 10 уменьшить в 10 раз\n");
	printf("11: ввод массива с клавиатуры\n");
	printf("21: сохранить массив в файл\n");
	printf("22: загрузить массив из файла\n");
	printf("31: сохранить массив в бинарь\n");
	printf("32: загрузить массив из бинаря\n");
	printf("41: удалить X строку из массива\n");
	printf("42: продублировать X столбец массива\n");
	printf("51: вариант А2\n");
	printf("52: вариант B2\n");
	printf("-1: выйти из программы\n");
}

int main(void) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand((unsigned int)time(NULL));

    size_t len = 0;
    if (getenv_s(&len, text_path, sizeof(text_path), "TEMP") != 0 || len == 0) {
        printf("Системная переменная TEMP не найдена.\n");
        return 1;
    }
    if (strcpy_s(binary_path, sizeof(binary_path), text_path) != 0 ||
        strcat_s(text_path, sizeof(text_path), "\\array.txt") != 0 ||
        strcat_s(binary_path, sizeof(binary_path), "\\array.bin") != 0) {
        printf("Путь к файлу слишком длинный.\n");
        return 1;
    }

    int choice = 0;
    do {
        print_array();
        printf("==============\n");
        menu();
        printf(">>> ");
        if (!read_int(&choice)) {
            if (feof(stdin))
                break;
            continue;
        }

        switch (choice) {
        case 1: fill(); break;
        case 2: zerofill(); break;
        case 3: randfill(); break;
        case 4: oddsupto10(); break;
        case 5: tensdownto10(); break;
        case 11: input_array(); break;
        case 21: save_array(); break;
        case 22: load_array(); break;
        case 31: binsave_array(); break;
        case 32: binload_array(); break;
        case 41: delete_row(); break;
        case 42: duplicate_column(); break;
        case 51: A2(); break;
        case 52: B2(); break;
        case -1: break;
        default: printf("Неизвестная команда.\n"); break;
        }
    } while (choice != -1);

    printf("Пока!\n");
    return 0;
}
