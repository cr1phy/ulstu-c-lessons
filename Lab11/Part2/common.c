#include <wtypes.h>
#include "common.h"
#include <stdio.h>

#define WIDTH 60
#define HEIGHT 40

#define N 10
#define M 15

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
	if (fopen_s(&f, path, "rb") != 0 || f == NULL)
		return;

	fread(&actions, sizeof(actions), 1, f);
	fread(&steps, sizeof(steps), 1, f);
	fread(&gold, sizeof(gold), 1, f);
	fread(map, sizeof(map), 1, f);

	fclose(f);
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
	char stats[256];
	sprintf_s(stats, sizeof(stats), "steps = %d   energy = %d   gold = %d", steps, energy, gold);
	TextOutA(hdc, WIDTH * N / 2, HEIGHT * M / 2 + 100, stats, (int)strlen(stats));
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
	for (int i = 1; i < N - 1; i++) {
		for (int j = 1; j < M - 1; j++) {
			if (map[i][j] == PLAYER) {
				if (map[i - 1][j] == WALL) map[i - 1][j] = EMPTY;
				if (map[i + 1][j] == WALL) map[i + 1][j] = EMPTY;
				if (map[i][j - 1] == WALL) map[i][j - 1] = EMPTY;
				if (map[i][j + 1] == WALL) map[i][j + 1] = EMPTY;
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

	for (int di = max(0, i - 2); di <= min(i + 2, N); di++)
		for (int dj = max(0, j - 2); dj <= min(j + 2, M); dj++)
			if (map[di][dj] == WALL)
				map[di][dj] = EMPTY;
}

void MidasHand() {
	for (int i = 1; i < N - 1; i++) {
		for (int j = 1; j < M - 1; j++) {
			if (map[i][j] == PLAYER) {
				if (map[i - 1][j] == WALL) doMidasHand(i - 1, j);
				if (map[i + 1][j] == WALL) doMidasHand(i + 1, j);
				if (map[i][j - 1] == WALL) doMidasHand(i, j - 1);
				if (map[i][j + 1] == WALL) doMidasHand(i, j + 1);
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