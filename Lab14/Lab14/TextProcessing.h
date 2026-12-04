#pragma once
#include <stdio.h>
#include "Dict.h"

// Чтение слов/разделителей из файла (код из лекции). Нужны и TextProcessing.c, и DictFile.c.
int getNextDelim(FILE* fp, char token[]);
int getNextWord(FILE* fp, char token[], int maxLen);

/* Один замер: словарь dict, файл словаря dictPath, текст textPath -> HTML outPath.
   Печатает времена t0..t3 (как в лекции) и последней строкой
   RESULT;загрузка;генерация;уничтожение;всего  — эту строку читает раннер.
   Возвращает 1 при успехе, 0 при ошибке (файл не открылся). */
int RunOne(const DictOps* dict, const char* dictPath, const char* textPath, const char* outPath);
