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

char path[1024];
char binary_path[1024];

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

static void randfill() {
	srand((unsigned int)time(NULL));
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			arr[i][j] = rand();
}

// 11.1.3
static void oddsupto10() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (arr[i][j] % 2 != 0)
				arr[i][j] *= 10;
}

// 11.1.4
static void tensdownto10() {
	for (int i = 0; i < n; i++)
		for (int j = 0; j < m; j++)
			if (arr[i][j] % 10 == 0)
				arr[i][j] /= 10;
}

// 11.1.5
static void input_array() {
	int temp_n, temp_m;

	printf("Сколько строк?\n>>> ");
	scanf_s("%d", &temp_n);
	if (0 >= temp_n || temp_n > MAX_N) {
		printf("Некорректное количество строк!\n");
		return;
	}

	printf("Сколько чисел в строке?\n>>> ");
	scanf_s("%d", &temp_m);
	if (0 >= temp_m || temp_m > MAX_M) {
		printf("Некорректное количество чисел для каждой строки!\n");
		return;
	}

	n = temp_n;
	m = temp_m;

	for (int i = 0; i < n; i++) {
		printf("(%d) >>> ", i + 1);
		for (int j = 0; j < m; j++) {
			scanf_s("%d", &arr[i][j]);
		}
	}
}

// 11.1.6
static void save_array() {
	FILE* fout = fopen(path, "wt");
	if (!fout) {
		printf("Файл не записан по неизвестной причине\n");
		return;
	}
	fprintf_s(fout, "%d\n", n);
	fprintf_s(fout, "%d\n", m);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			fprintf_s(fout, "%d ", arr[i][j]);
		}
		fprintf_s(fout, "\n");
	}
	fclose(fout);
}

// 11.1.6
// 11.1.6
static void load_array() {
    FILE* fin = fopen(path, "rt");
    if (!fin) {
        printf("Файла не существует\n");
        return;
    }

    int temp_n, temp_m;
    int temp[MAX_N][MAX_M] = { 0 };

    if (fscanf_s(fin, "%d%d", &temp_n, &temp_m) != 2 ||
        temp_n <= 0 || temp_n > MAX_N || temp_m <= 0 || temp_m > MAX_M) {
        printf("Некорректные размеры массива в файле!\n");
        fclose(fin);
        return;
    }

    for (int i = 0; i < temp_n; i++) {
        for (int j = 0; j < temp_m; j++) {
            if (fscanf_s(fin, "%d", &temp[i][j]) != 1) {
                printf("Некорректные данные в файле!\n");
                fclose(fin);
                return;
            }
        }
    }

    fclose(fin);
    memcpy(arr, temp, sizeof(arr));
    n = temp_n;
    m = temp_m;
}

// 11.1.7
static void binsave_array() {
	FILE* fout = fopen(binary_path, "wb");
	if (!fout) {
		printf("Файл не записался по непонятной причине\n");
		return;
	}

	fwrite(&n, sizeof(n), 1, fout);
	fwrite(&m, sizeof(m), 1, fout);
	fwrite(arr, sizeof(arr), 1, fout);

	fclose(fout);
}

// 11.1.7
// 11.1.7
static void binload_array() {
    FILE* fin = fopen(binary_path, "rb");
    if (!fin) {
        printf("Файла не существует\n");
        return;
    }

    int temp_n, temp_m;
    int temp[MAX_N][MAX_M];
    if (fread(&temp_n, sizeof(temp_n), 1, fin) != 1 ||
        fread(&temp_m, sizeof(temp_m), 1, fin) != 1 ||
        temp_n <= 0 || temp_n > MAX_N || temp_m <= 0 || temp_m > MAX_M ||
        fread(temp, sizeof(temp), 1, fin) != 1) {
        printf("Некорректный двоичный файл!\n");
        fclose(fin);
        return;
    }

    fclose(fin);
    memcpy(arr, temp, sizeof(arr));
    n = temp_n;
    m = temp_m;
}

static void delete_row_inner(int x) {
	for (int i = x; i < n - 1; i++) {
		for (int j = 0; j < m; j++) {
			arr[i][j] = arr[i + 1][j];
		}
	}
	n--;
}

// 11.1.8
static void delete_row() {
	int x;
	printf("Индекс строки?\n>>> ");
	scanf_s("%d", &x);

	if (0 > x || x >= n) {
		printf("Некорректный индекс строки!\n");
		return;
	}

	delete_row_inner(x);
}

// 11.1.9
static void duplicate_column() {
	int y;
	printf("Индекс столбца?\n>>> ");
	scanf_s("%d", &y);

	if (0 > y || y >= m) {
		printf("Некорректный индекс столбца!\n");
		return;
	}

	if (m >= MAX_M) {
		printf("Нельзя добавить столбец: массив заполнен.\n");
		return;
	}

	for (int c = m; c > y; c--) {
		for (int i = 0; i < n; i++) {
			arr[i][c] = arr[i][c - 1];
		}
	}
	m++;
}

// 11.1.10
static void A2() {
	int maximum = arr[0][0], minimum = arr[0][0];
	int i_min = 0, j_min = 0;
	int i_max = 0, j_max = 0;

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			if (maximum < arr[i][j]) {
				maximum = arr[i][j];
				i_max = i;
				j_max = j;
			}
			if (arr[i][j] < minimum) {
				minimum = arr[i][j];
				i_min = i;
				j_min = j;
			}
		}
	}

	int avg = (int)(((long long)maximum + minimum) / 2);
	for (int i = i_max; i < n; i++)
		for (int j = j_max; j >= 0; j--)
			arr[i][j] = avg;
	arr[i_max][j_max] = maximum;
}

// 11.1.11
static void B2() {
	int deletions[MAX_N];
	int len = 0;

	for (int i = 0; i < n && i < m; i++)
		if (arr[i][i] % 2 == 0)
			deletions[len++] = i;

	for (int j = 0; j < len; j++) {
		delete_row_inner(deletions[j] - j);
	}
}

static void print_array() {
	printf("!!!! print() !!!!\n");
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
	size_t len = 0;

	if (getenv_s(&len, path, sizeof(path), "TEMP") != 0 || len == 0) {
		printf("системная переменная TEMP не найдена\n");
		return 1;
	}
	if (strcpy_s(binary_path, sizeof(binary_path), path) != 0 ||
		strcat_s(binary_path, sizeof(binary_path), "\\array.bin") != 0 ||
		strcat_s(path, sizeof(path), "\\array.txt") != 0) {
		printf("путь не влез в буфер\n");
		return 1;
	}

	int n;
	do {
		print_array();
		printf("==============\n");
		menu();
		printf(">>> ");
		scanf_s("%d", &n);

		switch (n) {
		case 1:
			fill();
			break;
		case 2:
			zerofill();
			break;
		case 3:
			randfill();
			break;
		case 4:
			oddsupto10();
			break;
		case 5:
			tensdownto10();
			break;
		case 11:
			input_array();
			break;
		case 21:
			save_array();
			break;
		case 22:
			load_array();
			break;
		case 31:
			binsave_array();
			break;
		case 32:
			binload_array();
			break;
		case 41:
			delete_row();
			break;
		case 42:
			duplicate_column();
			break;
		case 51:
			A2();
			break;
		case 52:
			B2();
			break;
		}
	} while (n != -1);

	printf("Пока!\n");
	return 0;
}
