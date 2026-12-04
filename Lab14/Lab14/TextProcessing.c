//
// Сквозная задача: текст -> HTML, слова из словаря выделяются <b>жирным</b>.
// Код из лекции; изменения:
//   - словарь передаётся параметром (const DictOps* dict) вместо глобальных Insert/Member;
//   - пути к файлам приходят параметрами, а не из захардкоженных c:\Temp\...;
//   - main переехал в main.c, а замер времени — в функцию RunOne.
//
#define _CRT_SECURE_NO_WARNINGS
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <stdio.h>

#include "Dict.h"
#include "TextProcessing.h"

static int isalpha_my(unsigned char ch);

// Загрузка словаря в память: читаем слова из файла и каждое вставляем.
static int LoadDictionary(const DictOps* dict, const char* filename) {
	FILE* fin = fopen(filename, "rt");
	if (fin == NULL) {
		printf("File %s doesn't opened!\n", filename);
		return 0;
	}

	char token[MAX_LEN_WORD];

	// пока не конец файла
	while (!feof(fin)) {
		// пока есть разделитель - берем его (и выбрасываем)
		while (getNextDelim(fin, token)) {
		}
		// если есть слово - добавляем в словарь
		if (getNextWord(fin, token, MAX_LEN_WORD)) {
			dict->Insert(token);
		}
	}
	fclose(fin);
	return 1;
}

static int TextProcessing(const DictOps* dict, const char* filenameIn, const char* filenameOut) {
	FILE* fin = fopen(filenameIn, "rt");
	if (fin == NULL) {
		printf("File %s doesn't opened!\n", filenameIn);
		return 0;
	}

	FILE* fout = fopen(filenameOut, "wt");
	if (fout == NULL) {
		printf("File %s doesn't opened!\n", filenameOut);
		fclose(fin);
		return 0;
	}

	// Заголовок HTML документа
	fprintf(fout, "<!DOCTYPE html>");
	fprintf(fout, "<html>");
	fprintf(fout, "<head>");
	fprintf(fout, "<meta http-equiv=\"Content-Type\" content=\"text/html; charset=windows-1251\" />");
	fprintf(fout, "<title>HTML Document</title>");
	fprintf(fout, "</head>");
	fprintf(fout, "<body>");
	char token[MAX_LEN_WORD];

	while (!feof(fin)) {
		// выводим все разделители, экранируя < и >
		while (getNextDelim(fin, token)) {
			if (strcmp(token, "<") == 0) {
				fprintf(fout, "&lt;");
			}
			else if (strcmp(token, ">") == 0) {
				fprintf(fout, "&gt;");
			}
			else {
				if (strcmp(token, "\n") == 0) {
					fprintf(fout, "<br>");
				}
				fprintf(fout, "%s", token);
			}
		}
		// если есть слово — выводим, выделяя жирным, если оно есть в словаре
		if (getNextWord(fin, token, MAX_LEN_WORD)) {
			if (dict->Member(token)) {
				fprintf(fout, "<b>%s</b>", token);
			}
			else {
				fprintf(fout, "%s", token);
			}
		}
	}

	fprintf(fout, "</body>");
	fprintf(fout, "</html>");
	fclose(fin);
	fclose(fout);
	return 1;
}

int RunOne(const DictOps* dict, const char* dictPath, const char* textPath, const char* outPath) {
	printf("HTML file %s\nis created from text file %s\nwith highlighting words from %s\n"
		"dictionary implementation: %s\n\n", outPath, textPath, dictPath, dict->name);

	// clock() — время от старта ПРОЦЕССА. Поэтому раннер запускает каждый замер
	// отдельным процессом: иначе clock() копился бы от замера к замеру.
	// t0 - сколько прошло от старта программы до этого места
	clock_t t0 = clock();
	printf("t0 = %.3f sec \n", t0 / (double)CLOCKS_PER_SEC);

	dict->Create(dictPath);
	if (dict->loadsIntoMemory) {
		if (!LoadDictionary(dict, dictPath))
			return 0;
	}

	// t1 - окончание загрузки словаря
	clock_t t1 = clock();
	printf("t1 = %.3f sec \n", t1 / (double)CLOCKS_PER_SEC);

	if (!TextProcessing(dict, textPath, outPath)) {
		dict->Destroy();
		return 0;
	}

	// t2 - окончание конвертации текста
	clock_t t2 = clock();
	printf("t2 = %.3f sec \n", t2 / (double)CLOCKS_PER_SEC);

	dict->Destroy();

	// t3 - окончание уничтожения словаря
	clock_t t3 = clock();
	printf("t3 = %.3f sec \n", t3 / (double)CLOCKS_PER_SEC);

	double load    = (t1 - t0) / (double)CLOCKS_PER_SEC;
	double html    = (t2 - t1) / (double)CLOCKS_PER_SEC;
	double destroy = (t3 - t2) / (double)CLOCKS_PER_SEC; // в исходнике тут по ошибке было t3 - t1
	double total   = (t3 - t0) / (double)CLOCKS_PER_SEC;

	printf("t1 - t0 = %.3f sec (Run time of dictionary loading)\n", load);
	printf("t2 - t1 = %.3f sec (Run time of HTML generating)\n", html);
	printf("t3 - t2 = %.3f sec (Run time of dictionary destroying)\n", destroy);

	// Машиночитаемая строка для раннера. Точка с запятой — разделитель.
	printf("RESULT;%.3f;%.3f;%.3f;%.3f\n", load, html, destroy, total);
	return 1;
}

// Возвращает 1 - если из файла прочитан разделитель (он кладётся в token).
// Если в файле был не разделитель - возвращает 0.
int getNextDelim(FILE* fp, char token[])
{
	int ch = getc(fp);
	if (ch == EOF) {
		return 0;
	}
	if (isalpha_my((unsigned char)ch)) {
		ungetc(ch, fp);
		return 0;
	}
	token[0] = (unsigned char)ch;
	token[1] = '\0';
	return 1;
}

// Возвращает 1 - если из файла прочитано слово (кладётся в token,
// гарантируется длина не более maxLen-1 символов). Если букв не было - 0.
int getNextWord(FILE* fp, char token[], int maxLen)
{
	int i = 0;
	int ch;
	while (((ch = getc(fp)) != EOF) && (i < maxLen - 1)) {
		if (!isalpha_my((unsigned char)(ch))) {
			break;
		}
		token[i++] = ch;
	}
	ungetc(ch, fp);
	token[i] = '\0';
	if (i == 0)
		return 0;
	return 1;
}

// 1 - если ch буква. Латинские буквы (коды < 128) и русские в кодировке ANSI (cp1251).
static int isalpha_my(unsigned char ch) {
	if (isalpha(ch))
		return 1;

	// ANSI кодировка: А..Я = 192..223, а..я = 224..255
	if (ch >= 192 && ch <= 223)
		return 1;
	if (ch >= 224 && ch <= 255)
		return 1;

	return 0;
}
