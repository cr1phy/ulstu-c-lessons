#include <wtypes.h>
#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

enum Cell { EMPTY, PLAYER, WALL, GOLD, CELL_COUNT };

#define _ EMPTY
#define P PLAYER
#define W WALL
#define G GOLD

int map[N][M] = {
	{_, _, _, _, _,   _, _, _, _, _,   _, _, _, _, _},
	{_, P, _, _, _,   _, _, _, _, G,   _, _, _, _, _},
	{_, _, _, _, _,   _, _, _, _, G,   _, _, _, _, _},
	{_, _, _, G, G,   G, G, _, _, _,   G, G, _, _, _},
	{_, _, _, _, _,   _, G, _, _, _,   G, G, _, _, _},
	{_, _, _, _, _,   _, G, G, G, _,   _, _, _, _, _},
	{_, _, _, _, _,   _, _, _, G, _,   W, _, _, W, _},
	{_, _, _, _, _,   _, _, W, _, _,   W, _, _, W, _},
	{_, _, _, _, _,   _, W, W, W, W,   W, W, W, W, _},
	{_, _, _, _, _,   _, _, _, _, _,   _, _, _, _, _}
};

#undef _
#undef P
#undef W
#undef G

int steps = 0;
int gold = 0;
int actions = 0;

#define START 15 // начальная энергия
#define GAIN 5 // топливо от одного золота

int energy = 0;

// Пояснения о препятствиях и действиях игрока.
WCHAR gameMessage[160] = L"Стрелки - движение. Синий - игрок, чёрный - стена, жёлтый - золото.";

void save() {
	char dir[260];
	size_t len = 0;
	if (getenv_s(&len, dir, sizeof(dir), "TEMP") != 0 || len == 0)
		return;

	char path[300];
	sprintf_s(path, sizeof(path), "%s\\game.bin", dir);

	FILE* f = NULL;
	if (fopen_s(&f, path, "wb") != 0 || f == NULL)
		return;

	fwrite(&actions, sizeof(actions), 1, f);
	fwrite(&steps, sizeof(steps), 1, f);
	fwrite(&gold, sizeof(gold), 1, f);
	fwrite(map, sizeof(map), 1, f);

	fclose(f);
}

void load() {
    char dir[260];
    size_t len = 0;
    if (getenv_s(&len, dir, sizeof(dir), "TEMP") != 0 || len == 0)
        return;

    char path[300];
    sprintf_s(path, sizeof(path), "%s\\game.bin", dir);

    FILE* f = NULL;
    if (fopen_s(&f, path, "rb") != 0 || f == NULL) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Файл сохранения не найден.");
        return;
    }

    int new_actions, new_steps, new_gold;
    int new_map[N][M];
    int ok = fread(&new_actions, sizeof(new_actions), 1, f) == 1
        && fread(&new_steps, sizeof(new_steps), 1, f) == 1
        && fread(&new_gold, sizeof(new_gold), 1, f) == 1
        && fread(new_map, sizeof(new_map), 1, f) == 1;
    if (ok && fgetc(f) != EOF)
        ok = 0;
    fclose(f);

    if (ok && (new_actions < 0 || new_steps < 0 || new_gold < 0 ||
        new_steps > new_actions || new_gold > new_steps))
        ok = 0;

    int players = 0;
    if (ok) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < M; j++) {
                if (new_map[i][j] < EMPTY || new_map[i][j] >= CELL_COUNT)
                    ok = 0;
                if (new_map[i][j] == PLAYER)
                    players++;
            }
        }
        if (players != 1)
            ok = 0;
    }

    if (!ok) {
        wcscpy_s(gameMessage, _countof(gameMessage),
            L"Сохранение повреждено. Игровое поле не изменено.");
        return;
    }

    actions = new_actions;
    steps = new_steps;
    gold = new_gold;
    memcpy(map, new_map, sizeof(map));
    calculateEnergy();
    wcscpy_s(gameMessage, _countof(gameMessage), L"Игра успешно загружена.");
}

void calculateEnergy() {
	energy = START - actions + gold * GAIN;
}

void drawMap(HDC hdc) {
	// кисть для каждого типа клетки; индекс = значение enum Cell,
	// поэтому порядок строк ниже не важен
	HBRUSH brush[CELL_COUNT] = {
		[EMPTY] = CreateSolidBrush(RGB(200, 200, 200)), // серый
		[PLAYER] = CreateSolidBrush(RGB(0, 0, 255)),     // синий
		[WALL] = CreateSolidBrush(RGB(0, 0, 0)),       // черный
		[GOLD] = CreateSolidBrush(RGB(255, 255, 0)),   // желтый
	};

	int i, j;

	for (i = 0; i < N; i++) {
		for (j = 0; j < M; j++) {

			int x1 = j * WIDTH;
			int x2 = (j + 1) * WIDTH;
			int y1 = i * HEIGHT;
			int y2 = (i + 1) * HEIGHT;

			RECT r = { x1, y1, x2, y2 };
			FillRect(hdc, &r, brush[map[i][j]]);
		}
	}

	// Все кисти удаляем!!!
	for (i = 0; i < CELL_COUNT; i++)
		DeleteObject(brush[i]);
}

void drawStats(HDC hdc) {
    WCHAR stats[160];
    swprintf_s(stats, _countof(stats),
        L"Шаги: %d    Энергия: %d    Золото: %d    Действия: %d",
        steps, energy, gold, actions);
    TextOutW(hdc, 12, N * HEIGHT + 12, stats, (int)wcslen(stats));
    TextOutW(hdc, 12, N * HEIGHT + 40, gameMessage, (int)wcslen(gameMessage));

    // Для подсказок используется шрифт, уже выбранный в контексте рисования.
    const WCHAR* left[] = {
        L"Стрелки - перемещение",
        L"L - поставить стену слева",
        L"R - создать золото справа (нужно 10 энергии)",
        L"U / D - убрать стену сверху / снизу",
        L"Y - сохранить игру"
    };
    const WCHAR* right[] = {
        L"Z - убрать все стены справа в строке",
        L"A - убрать соседние стены",
        L"O - убрать стены в радиусе 2 клеток",
        L"M - превратить соседние стены в золото",
        L"H - загрузить игру"
    };
    const WCHAR* title = L"УПРАВЛЕНИЕ";
    TextOutW(hdc, 12, N * HEIGHT + 72, title, (int)wcslen(title));
    for (int k = 0; k < 5; k++) {
        TextOutW(hdc, 12, N * HEIGHT + 100 + k * 25, left[k], (int)wcslen(left[k]));
        TextOutW(hdc, 475, N * HEIGHT + 100 + k * 25, right[k], (int)wcslen(right[k]));
    }

    const WCHAR* colors = L"Цвета: синий - игрок, чёрный - стена, жёлтый - золото, серый - пустая клетка.";
    const WCHAR* rules = L"Действие расходует 1 энергию. Найденное золото даёт +5 энергии.";
    TextOutW(hdc, 12, N * HEIGHT + 236, colors, (int)wcslen(colors));
    TextOutW(hdc, 12, N * HEIGHT + 262, rules, (int)wcslen(rules));
}


// Сообщаем, что находится в направлении движения, не меняя карту.
void describeObstacle(int di, int dj) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (map[i][j] != PLAYER)
                continue;

            int r = i + di, c = j + dj;
            if (r < 0 || r >= N || c < 0 || c >= M)
                wcscpy_s(gameMessage, _countof(gameMessage), L"Вы уперлись в границу поля.");
            else if (map[r][c] == WALL)
                wcscpy_s(gameMessage, _countof(gameMessage), L"Вы наткнулись на стену.");
            else if (map[r][c] == GOLD)
                wcscpy_s(gameMessage, _countof(gameMessage), L"Вы нашли золото! +5 энергии.");
            else
                wcscpy_s(gameMessage, _countof(gameMessage), L"Вы перешли на свободную клетку.");
            return;
        }
    }
}

void Left() {
	int i, j;

	for (i = 0; i < N; i++) {
		for (j = 1; j < M; j++) {
			if (map[i][j] == PLAYER) {
				if (map[i][j - 1] == EMPTY) {
					map[i][j - 1] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
				}
				else if (map[i][j - 1] == GOLD) {
					map[i][j - 1] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
					gold++;
				}
			}
		}
	}


}

void Right() {
	int i, j;

	for (i = 0; i < N; i++) {
		for (j = M - 2; j >= 0; j--) {
			if (map[i][j] == PLAYER) {
				if (map[i][j + 1] == EMPTY) {
					map[i][j + 1] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
				}
				else if (map[i][j + 1] == GOLD) {
					map[i][j + 1] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
					gold++;
				}
			}
		}
	}
}

void Up() {
	for (int i = 1; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (map[i][j] == PLAYER) {
				if (map[i - 1][j] == EMPTY) {
					map[i - 1][j] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
				}
				else if (map[i - 1][j] == GOLD) {
					map[i - 1][j] = PLAYER;
					map[i][j] = EMPTY;
					gold++;
					steps++;
				}
			}
		}
	}
}

void Down() {
	for (int i = N - 2; i >= 0; i--) {
		for (int j = 0; j < M; j++) {
			if (map[i][j] == PLAYER) {
				if (map[i + 1][j] == EMPTY) {
					map[i + 1][j] = PLAYER;
					map[i][j] = EMPTY;
					steps++;
				}
				else if (map[i + 1][j] == GOLD) {
					map[i + 1][j] = PLAYER;
					map[i][j] = EMPTY;
					gold++;
					steps++;
				}
			}
		}
	}
}

void InsertWallLeft() {
	for (int i = 0; i < N; i++)
		for (int j = 1; j < M; j++)
			if (map[i][j] == PLAYER && map[i][j - 1] == EMPTY)
				map[i][j - 1] = WALL;
}

void InsertGoldRight() {
	for (int i = 0; i < N; i++)
		for (int j = 0; j < M - 1; j++)
			if (map[i][j] == PLAYER && map[i][j + 1] == EMPTY)
				map[i][j + 1] = GOLD;
}

// разрушение стены сверху
void DeleteWallUp() {
	for (int i = 1; i < N; i++)
		for (int j = 0; j < M; j++)
			if (map[i][j] == PLAYER && map[i - 1][j] == WALL)
				map[i - 1][j] = EMPTY;
}

// разрушение стены снизу
void DeleteWallDown() {
	for (int i = 0; i < N - 1; i++)
		for (int j = 0; j < M; j++)
			if (map[i][j] == PLAYER && map[i + 1][j] == WALL)
				map[i + 1][j] = EMPTY;
}

void DeleteRightWalls() {
	int isPlayer = 0;

	for (int i = 0; i < N; i++) {
		if (isPlayer) break;
		for (int j = 0; j < M; j++) {
			if (map[i][j] == PLAYER) {
				isPlayer = 1;
				continue;
			}
			if (isPlayer && map[i][j] == WALL) map[i][j] = EMPTY;
		}
	}
}

void DeleteWallsNearby() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (map[i][j] == PLAYER) {
                if (i > 0 && map[i - 1][j] == WALL) map[i - 1][j] = EMPTY;
                if (i < N - 1 && map[i + 1][j] == WALL) map[i + 1][j] = EMPTY;
                if (j > 0 && map[i][j - 1] == WALL) map[i][j - 1] = EMPTY;
                if (j < M - 1 && map[i][j + 1] == WALL) map[i][j + 1] = EMPTY;
            }
        }
    }
}

void DeleteWallsDist2() {
	int i, j;
	int isFound = 0;
	
	for (i = 0; i < N; i++) {
		for (j = 0; j < M; j++) {
			if (map[i][j] == PLAYER)
				isFound = 1;
			if (isFound) break;
		}
		if (isFound) break;
	}

	for (int di = max(0, i - 2); di <= min(i + 2, N - 1); di++)
		for (int dj = max(0, j - 2); dj <= min(j + 2, M - 1); dj++)
			if (map[di][dj] == WALL)
				map[di][dj] = EMPTY;
}

static void doMidasHand(int i, int j);

void MidasHand() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            if (map[i][j] == PLAYER) {
                if (i > 0 && map[i - 1][j] == WALL) doMidasHand(i - 1, j);
                if (i < N - 1 && map[i + 1][j] == WALL) doMidasHand(i + 1, j);
                if (j > 0 && map[i][j - 1] == WALL) doMidasHand(i, j - 1);
                if (j < M - 1 && map[i][j + 1] == WALL) doMidasHand(i, j + 1);
            }
        }
    }
}

static void doMidasHand(int i, int j) {
	if (map[i][j] == WALL) {
		map[i][j] = GOLD;
		if (i > 0) doMidasHand(i - 1, j);
		if (i < N - 1) doMidasHand(i + 1, j);
		if (j > 0) doMidasHand(i, j - 1);
		if (j < M - 1) doMidasHand(i, j + 1);
	}
}