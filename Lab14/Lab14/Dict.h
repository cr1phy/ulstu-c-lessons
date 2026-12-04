#pragma once
/*
АТД «Словарь» — интерфейс.

Основные операции СЛОВАРЯ:  INSERT, MEMBER
Служебные функции СЛОВАРЯ: CREATE, DESTROY

В лекции интерфейс — это четыре глобальные функции Insert/Member/Create/Destroy,
и в проект подключается ровно ОДИН файл реализации (остальные исключаются из сборки).

Здесь у нас 5+ реализаций в одной программе, поэтому:
  - в каждом DictXxx.c функции объявлены static (видны только внутри своего файла,
    имена больше не конфликтуют при линковке);
  - каждый файл «публикует» наружу одну структуру DictOps — набор указателей
    на свои функции. Это «таблица операций» (так же устроены, например, драйверы в ядре Linux).

Вызов dict->Member(word) делает то же, что Member(word) в лекции,
только конкретная реализация выбирается во время работы программы, а не при сборке.
*/

// Максимальная длина слова в словаре (вместе с '\0')
#define MAX_LEN_WORD 80

typedef struct DictOps {
	const char* name;   // короткое имя для командной строки: "list", "tree", "hash"...
	const char* title;  // как называется лист в файле отчёта: "Список", "Дерево"...

	/* 1 — словарь сначала загружается в память (Create + Insert каждого слова);
	   0 — реализация 0 «на файле»: ничего не загружаем, Member каждый раз читает файл словаря. */
	int loadsIntoMemory;

	/* CREATE - создает словарь. Вызывается перед началом использования словаря.
	   dictPath нужен только реализации «на файле» (ей надо знать, какой файл читать),
	   остальные реализации этот параметр игнорируют. */
	void (*Create)(const char* dictPath);

	/* INSERT – добавляет элемент в множество. */
	void (*Insert)(char* word);

	/* MEMBER – сообщает, является ли указанный элемент членом данного множества (1) или нет (0). */
	int (*Member)(char* word);

	/* DESTROY - уничтожает словарь. Вызывается после окончания использования словаря. */
	void (*Destroy)(void);
} DictOps;

// Реализации. Каждая определена в своём .c-файле.
extern const DictOps DictFile;          // 0. Без загрузки в память   (DictFile.c)
extern const DictOps DictList;          // 1. Связанный список        (DictList.c)
extern const DictOps DictTree;          // 2. Двоичное дерево поиска  (DictTree.c)
extern const DictOps DictHash;          // 3. Хэш, 13267 ячеек        (DictHash.c)
extern const DictOps DictHash13;        //    Хэш 2: 13 ячеек
extern const DictOps DictHash1;         //    Хэш 3: 1 ячейка
extern const DictOps DictHashFirstChar; //    Хэш 4: хэш = первая буква
extern const DictOps DictHashFnv;       //    12*: своя хэш-функция (FNV-1a)
extern const DictOps DictHashOpen;      //    ***: открытая адресация, 40009 ячеек
extern const DictOps DictHashOpen20k;   //    ***: открытая адресация, 20011 ячеек
extern const DictOps DictArray;         // 4. Неотсортированный массив (DictArray.c)
extern const DictOps DictSortedArray;   // 5. Отсортированный массив  (DictSortedArray.c)

// Список всех реализаций (определён в main.c) — по нему ходит раннер.
extern const DictOps* const ALL_DICTS[];
extern const int ALL_DICTS_COUNT;

// Найти реализацию по короткому имени ("tree" -> &DictTree). Если нет такой — NULL.
const DictOps* FindDict(const char* name);
