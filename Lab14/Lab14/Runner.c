//
// Раннер: автоматизирует множественные запуски программы (пункт ** в задании ЛР14).
//
// Как работает:
//   1. Находит в текущей папке словари dict*.txt и тексты Texts/*.txt.
//   2. Для каждой комбинации «реализация x текст x словарь» запускает
//      ЭТУ ЖЕ программу как отдельный процесс:  Lab14.exe hash dict3.txt Tolkien.txt Out/...
//      и читает её вывод через трубу (popen). В выводе ищет строку RESULT;...
//   3. Каждую комбинацию гоняет REPEATS раз и берёт минимальное время
//      (минимум меньше всего зависит от того, что параллельно делала ОС).
//   4. Печатает итог в stdout: по таблице на реализацию, «как листы отчёта»:
//        строки — тексты, столбцы — словари.
//      Ход работы (какой замер идёт сейчас) печатается в stderr. Поэтому
//        Lab14.exe > report.txt
//      положит в файл только таблицы, а прогресс всё равно будет виден в консоли.
//
// Почему отдельный процесс, а не просто вызвать RunOne в цикле:
//   - clock() считает время от старта процесса, в новом процессе отсчёт честный;
//   - каждый замер начинается с «чистой» памяти, прошлые замеры на него не влияют;
//   - если какая-то реализация упадёт, упадёт только один замер, а не весь прогон.
//
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>          // _getcwd, _mkdir
#define popen  _popen
#define pclose _pclose
#define getcwd _getcwd
#define PATH_SEP "\\"
#else
#include <dirent.h>          // opendir/readdir — список файлов в папке
#include <sys/stat.h>        // stat, mkdir
#include <unistd.h>          // getcwd, readlink
#define PATH_SEP "/"
#endif

#include "Dict.h"
#include "Runner.h"

#define REPEATS 3            // сколько раз повторять каждый замер (берём минимум)
#define SLOW_RUN 1.0         // замеры дольше стольких секунд не повторяем
#define MAX_FILES 64         // максимум словарей / текстов
#define MAX_PATH_LEN 1024

// Реализацию 0 («на файле») в отчёте на больших текстах (Tolkien, Tolkien2)
// проверяют только с маленькими словарями dict0/dict0a/dict0b, остальное —
// «не проверяем» (иначе работала бы часами). «Большой» = больше этого размера.
#define FILE_IMPL_MAX_TEXT_SIZE (300L * 1024)

// Особые значения в таблице результатов
#define RES_SKIPPED (-1.0)   // не проверяем
#define RES_ERROR   (-2.0)   // замер не удался

typedef struct {
	char path[MAX_PATH_LEN]; // путь для открытия, например Dictionaries/dict3.txt
	char name[256];          // только имя файла: dict3.txt
	long size;               // размер в байтах
} FileInfo;

// ---------- Мелкие помощники ----------

// Сравнение начала/конца строки без учёта регистра (в Windows Dict0.TXT == dict0.txt)
static int startsWithI(const char* s, const char* prefix) {
	while (*prefix) {
		if (tolower((unsigned char)*s) != tolower((unsigned char)*prefix))
			return 0;
		s++;
		prefix++;
	}
	return 1;
}

static int endsWithI(const char* s, const char* suffix) {
	size_t ls = strlen(s), lx = strlen(suffix);
	return ls >= lx && startsWithI(s + ls - lx, suffix);
}

// Число в строку с запятой вместо точки — так его поймёт русский Excel.
static void fmtNum(char* buf, size_t bufSize, double x) {
	snprintf(buf, bufSize, "%.3f", x);
	for (char* p = buf; *p; p++)
		if (*p == '.') *p = ',';
}

// Значение ячейки таблицы: число, «-» (не проверяем) или «ERR» (ошибка).
// Одно слово без пробелов — чтобы столбцы не разъезжались и Excel
// («Данные -> Текст по столбцам», разделитель — пробел) разрезал их правильно.
static void fmtCell(char* buf, size_t bufSize, double x) {
	if (x == RES_SKIPPED)
		snprintf(buf, bufSize, "-");
	else if (x == RES_ERROR)
		snprintf(buf, bufSize, "ERR");
	else
		fmtNum(buf, bufSize, x);
}

// ---------- Список файлов в папке ----------
// Добавляет в files[] все файлы из папки dir, имя которых начинается с prefix
// и заканчивается на suffix. Возвращает новое количество файлов.
// Для Windows и Linux/macOS API разные, поэтому две версии.
static int listFiles(const char* dir, const char* prefix, const char* suffix,
	FileInfo files[], int count) {
#ifdef _WIN32
	char pattern[MAX_PATH_LEN];
	snprintf(pattern, sizeof(pattern), "%s" PATH_SEP "*", dir);

	WIN32_FIND_DATAA fd;
	HANDLE h = FindFirstFileA(pattern, &fd);   // первый файл в папке
	if (h == INVALID_HANDLE_VALUE)
		return count;                          // папки нет — просто ничего не добавляем
	do {
		if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			continue;                          // подпапки пропускаем
		if (!startsWithI(fd.cFileName, prefix) || !endsWithI(fd.cFileName, suffix))
			continue;
		if (count >= MAX_FILES)
			break;
		FileInfo* f = &files[count++];
		snprintf(f->path, sizeof(f->path), "%s" PATH_SEP "%s", dir, fd.cFileName);
		snprintf(f->name, sizeof(f->name), "%s", fd.cFileName);
		f->size = (long)fd.nFileSizeLow;
	} while (FindNextFileA(h, &fd));           // следующий файл
	FindClose(h);
#else
	DIR* d = opendir(dir);
	if (d == NULL)
		return count;
	struct dirent* e;
	while ((e = readdir(d)) != NULL) {
		if (!startsWithI(e->d_name, prefix) || !endsWithI(e->d_name, suffix))
			continue;
		char path[MAX_PATH_LEN];
		snprintf(path, sizeof(path), "%s" PATH_SEP "%s", dir, e->d_name);
		struct stat st;
		if (stat(path, &st) != 0 || !S_ISREG(st.st_mode))
			continue;                          // не обычный файл — пропускаем
		if (count >= MAX_FILES)
			break;
		FileInfo* f = &files[count++];
		snprintf(f->path, sizeof(f->path), "%s", path);
		snprintf(f->name, sizeof(f->name), "%s", e->d_name);
		f->size = (long)st.st_size;
	}
	closedir(d);
#endif
	return count;
}

// ---------- Сортировки (для qsort) ----------

// Словари — в порядке столбцов отчёта: dict0..dict3, потом dict0a..dict3a, потом dict0b..dict3b.
// Ключ: сначала хвост после номера ("", "a", "b"), потом сам номер.
static void dictKey(const char* name, char* tail, size_t tailSize, long* num) {
	const char* p = name + 4;                 // пропускаем "dict"
	char* end;
	*num = strtol(p, &end, 10);               // читаем номер, end — сразу после цифр
	size_t n = 0;
	while (end[n] && end[n] != '.' && n + 1 < tailSize) {
		tail[n] = (char)tolower((unsigned char)end[n]);
		n++;
	}
	tail[n] = '\0';
}

static int compareDicts(const void* a, const void* b) {
	const FileInfo* x = (const FileInfo*)a;
	const FileInfo* y = (const FileInfo*)b;
	char tx[32], ty[32];
	long nx, ny;
	dictKey(x->name, tx, sizeof(tx), &nx);
	dictKey(y->name, ty, sizeof(ty), &ny);
	int c = strcmp(tx, ty);
	if (c != 0)
		return c;
	return (nx > ny) - (nx < ny);
}

// Тексты — по размеру: Alice, Tolkien, Tolkien2 (как строки в отчёте)
static int compareTexts(const void* a, const void* b) {
	const FileInfo* x = (const FileInfo*)a;
	const FileInfo* y = (const FileInfo*)b;
	return (x->size > y->size) - (x->size < y->size);
}

// ---------- Запуск одного замера ----------

// Путь к самому себе, чтобы запускать себя же.
static void getSelfPath(const char* argv0, char* buf, size_t bufSize) {
#ifdef _WIN32
	(void)argv0;
	GetModuleFileNameA(NULL, buf, (DWORD)bufSize);  // полный путь к Lab14.exe
#else
	ssize_t n = readlink("/proc/self/exe", buf, bufSize - 1);  // Linux
	if (n > 0)
		buf[n] = '\0';
	else
		snprintf(buf, bufSize, "%s", argv0);         // macOS: как запустили
#endif
}

/* Запускает «self имя_реализации словарь текст out.html» и ждёт окончания.
   res[0..3] = загрузка, генерация, уничтожение, всего. Возвращает 1 при успехе. */
static int runOnce(const char* self, const DictOps* dict,
	const char* dictPath, const char* textPath, const char* outPath, double res[4]) {
	char cmd[4 * MAX_PATH_LEN + 64];
#ifdef _WIN32
	// _popen отдаёт строку в cmd.exe. Если команда начинается с кавычки,
	// cmd срезает первую и последнюю кавычку строки — поэтому вся команда
	// оборачивается ещё в одну пару кавычек.
	snprintf(cmd, sizeof(cmd), "\"\"%s\" %s \"%s\" \"%s\" \"%s\"\"",
		self, dict->name, dictPath, textPath, outPath);
#else
	snprintf(cmd, sizeof(cmd), "\"%s\" %s \"%s\" \"%s\" \"%s\"",
		self, dict->name, dictPath, textPath, outPath);
#endif

	fflush(stdout);                 // чтобы наш вывод не перемешался с выводом ребёнка
	FILE* pipe = popen(cmd, "r");   // запустить процесс и читать его stdout как файл
	if (pipe == NULL)
		return 0;

	int found = 0;
	char line[1024];
	while (fgets(line, sizeof(line), pipe) != NULL) {
		if (strncmp(line, "RESULT;", 7) == 0) {
			if (sscanf(line + 7, "%lf;%lf;%lf;%lf", &res[0], &res[1], &res[2], &res[3]) == 4)
				found = 1;
		}
	}
	int exitCode = pclose(pipe);    // дождаться завершения и получить код возврата
	return found && exitCode == 0;
}

// ---------- Главная функция раннера ----------

// Ширина столбца в таблице (символов). Самое длинное имя — "dict0a.txt" (10).
#define COL_WIDTH 12

// Печать итоговой таблицы одной реализации в stdout
static void printTable(const DictOps* dict, double table[MAX_FILES][MAX_FILES],
	const FileInfo texts[], int nTexts, const FileInfo dicts[], int nDicts) {
	printf("%s (%s) - всего, с\n", dict->title, dict->name);

	// Шапка: пустая ячейка над названиями текстов, потом имена словарей.
	// %-*s — «выровнять влево по ширине, ширину взять из аргумента».
	printf("%-*s", COL_WIDTH + 2, "");
	for (int d = 0; d < nDicts; d++)
		printf("%-*s", COL_WIDTH, dicts[d].name);
	printf("\n");

	for (int t = 0; t < nTexts; t++) {
		printf("%-*s", COL_WIDTH + 2, texts[t].name);
		for (int d = 0; d < nDicts; d++) {
			char cell[32];
			fmtCell(cell, sizeof(cell), table[t][d]);
			printf("%-*s", COL_WIDTH, cell);
		}
		printf("\n");
	}
	printf("\n");
	fflush(stdout);
}

int RunAll(const char* argv0, const DictOps* only) {
	static FileInfo dicts[MAX_FILES];
	static FileInfo texts[MAX_FILES];
	// total[текст][словарь] — итоговое время текущей реализации (минимум из повторов)
	static double total[MAX_FILES][MAX_FILES];

	// stderr — «служебный» поток: прогресс и ошибки. stdout — только результат.
	char cwd[MAX_PATH_LEN];
	if (getcwd(cwd, sizeof(cwd)) == NULL)
		snprintf(cwd, sizeof(cwd), "?");
	fprintf(stderr, "Рабочая папка (pwd): %s\n", cwd);

	// 1. Ищем файлы
	int nDicts = listFiles(".", "dict", ".txt", dicts, 0);
	nDicts = listFiles("Dictionaries", "dict", ".txt", dicts, nDicts);
	int nTexts = listFiles("Texts", "", ".txt", texts, 0);

	if (nDicts == 0 || nTexts == 0) {
		fprintf(stderr, "Не нашёл словари (dict*.txt или Dictionaries/dict*.txt) или тексты (Texts/*.txt).\n");
		fprintf(stderr, "Запусти программу из папки, где они лежат (в репозитории это Lab14/Ext).\n");
		return 1;
	}
	qsort(dicts, nDicts, sizeof(FileInfo), compareDicts);
	qsort(texts, nTexts, sizeof(FileInfo), compareTexts);

	fprintf(stderr, "Словари (%d):", nDicts);
	for (int i = 0; i < nDicts; i++) fprintf(stderr, " %s", dicts[i].name);
	fprintf(stderr, "\nТексты (%d):", nTexts);
	for (int i = 0; i < nTexts; i++) fprintf(stderr, " %s", texts[i].name);
	fprintf(stderr, "\n\n");

	// Какие реализации гоняем
	const DictOps* impls[32];
	int nImpls = 0;
	for (int i = 0; i < ALL_DICTS_COUNT && nImpls < 32; i++)
		if (only == NULL || ALL_DICTS[i] == only)
			impls[nImpls++] = ALL_DICTS[i];

	char self[MAX_PATH_LEN];
	getSelfPath(argv0, self, sizeof(self));

	// Папка для HTML-результатов. Ошибку «уже существует» игнорируем.
#ifdef _WIN32
	_mkdir("Out");
#else
	mkdir("Out", 0755);
#endif

	printf("Время в секундах: минимум из %d запусков (замеры дольше %.0f с - один запуск).\n",
		REPEATS, SLOW_RUN);
	printf("\"-\" - не проверяем, \"ERR\" - замер не удался.\n\n");

	int totalRuns = nImpls * nTexts * nDicts;
	int runNo = 0;
	time_t started = time(NULL);

	// 2. Перебор всех комбинаций
	for (int im = 0; im < nImpls; im++) {
		const DictOps* dict = impls[im];

		for (int t = 0; t < nTexts; t++) {
			char outPath[MAX_PATH_LEN];
			snprintf(outPath, sizeof(outPath), "Out" PATH_SEP "%s.html", texts[t].name);

			for (int d = 0; d < nDicts; d++) {
				runNo++;
				fprintf(stderr, "[%3d/%d] %-10s %-14s %-12s ", runNo, totalRuns,
					dict->name, texts[t].name, dicts[d].name);

				char tail[32];
				long dictNum;
				dictKey(dicts[d].name, tail, sizeof(tail), &dictNum);
				if (!dict->loadsIntoMemory && texts[t].size > FILE_IMPL_MAX_TEXT_SIZE && dictNum != 0) {
					total[t][d] = RES_SKIPPED;
					fprintf(stderr, "не проверяем\n");
					continue;
				}

				// 3. До REPEATS повторов, запоминаем самый быстрый.
				// Если замер идёт дольше SLOW_RUN секунд, не повторяем: шум ОС
				// там — доли процента, а лишняя минута на каждый повтор — это часы.
				double best[4] = { 0 };
				int okCount = 0;
				for (int r = 0; r < REPEATS; r++) {
					if (okCount > 0 && best[3] >= SLOW_RUN)
						break;
					double res[4];
					if (runOnce(self, dict, dicts[d].path, texts[t].path, outPath, res)) {
						if (okCount == 0 || res[3] < best[3])
							memcpy(best, res, sizeof(best));
						okCount++;
					}
				}

				if (okCount == 0) {
					total[t][d] = RES_ERROR;
					fprintf(stderr, "ОШИБКА (запусти вручную: %s %s %s %s)\n",
						dict->name, dicts[d].path, texts[t].path, outPath);
					continue;
				}

				total[t][d] = best[3];
				char s0[32], s1[32], s3[32];
				fmtNum(s0, sizeof(s0), best[0]);
				fmtNum(s1, sizeof(s1), best[1]);
				fmtNum(s3, sizeof(s3), best[3]);
				fprintf(stderr, "%s с (загрузка %s, HTML %s)\n", s3, s0, s1);
			}
		}

		// 4. Реализация готова — сразу печатаем её таблицу,
		// не дожидаясь остальных (полный прогон идёт ~20 минут).
		fprintf(stderr, "\n");
		printTable(dict, total, texts, nTexts, dicts, nDicts);
	}

	fprintf(stderr, "Готово за %ld с.\n", (long)(time(NULL) - started));
	return 0;
}
