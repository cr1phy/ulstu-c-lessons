#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define START 15
#define GAIN 5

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
int energy = START;
WCHAR gameMessage[160] = L"Стрелки — движение. Синий — игрок, чёрный — стена, жёлтый — золото.";

static int playerPosition(int* row, int* col) {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++)
            if (map[i][j] == PLAYER) {
                *row = i;
                *col = j;
                return 1;
            }
    return 0;
}

static int savePath(char* path, size_t size) {
    char directory[1024];
    size_t length = 0;
    if (getenv_s(&length, directory, sizeof(directory), "TEMP") != 0 || length == 0)
        return 0;
    return sprintf_s(path, size, "%s\\game.bin", directory) > 0;
}

typedef struct GameSave {
    int actions;
    int steps;
    int gold;
    int map[N][M];
} GameSave;

static int validSave(const GameSave* state) {
    if (state->actions < 0 || state->steps < 0 || state->gold < 0 ||
        state->steps > state->actions || state->gold > state->steps)
        return 0;

    int players = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            if (state->map[i][j] < EMPTY || state->map[i][j] >= CELL_COUNT)
                return 0;
            if (state->map[i][j] == PLAYER)
                players++;
        }
    return players == 1;
}

int save(void) {
    char path[1100];
    if (!savePath(path, sizeof(path))) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Не удалось определить путь к сохранению.");
        return 0;
    }
    FILE* file = NULL;
    if (fopen_s(&file, path, "wb") != 0 || file == NULL) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Не удалось открыть файл сохранения.");
        return 0;
    }
    GameSave state = { 0 };
    state.actions = actions;
    state.steps = steps;
    state.gold = gold;
    memcpy(state.map, map, sizeof(map));
    int ok = fwrite(&state, sizeof(state), 1, file) == 1;
    if (fclose(file) != 0)
        ok = 0;
    wcscpy_s(gameMessage, _countof(gameMessage),
        ok ? L"Игра сохранена в папке TEMP (game.bin)." : L"Ошибка записи сохранения.");
    return ok;
}

int load(void) {
    char path[1100];
    if (!savePath(path, sizeof(path))) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Не удалось определить путь к сохранению.");
        return 0;
    }
    FILE* file = NULL;
    if (fopen_s(&file, path, "rb") != 0 || file == NULL) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Сохранение не найдено.");
        return 0;
    }
    GameSave state;
    int ok = fread(&state, sizeof(state), 1, file) == 1;
    if (ok && fgetc(file) != EOF)
        ok = 0;
    fclose(file);
    if (!ok || !validSave(&state)) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Файл сохранения повреждён. Состояние не изменено.");
        return 0;
    }
    actions = state.actions;
    steps = state.steps;
    gold = state.gold;
    memcpy(map, state.map, sizeof(map));
    calculateEnergy();
    wcscpy_s(gameMessage, _countof(gameMessage), L"Игра загружена.");
    return 1;
}

void calculateEnergy(void) {
    energy = START - actions + gold * GAIN;
}

void drawMap(HDC hdc) {
    HBRUSH brushes[CELL_COUNT] = {
        CreateSolidBrush(RGB(200, 200, 200)),
        CreateSolidBrush(RGB(0, 0, 255)),
        CreateSolidBrush(RGB(0, 0, 0)),
        CreateSolidBrush(RGB(255, 215, 0))
    };

    for (int i = 0; i < N; i++)
        for (int j = 0; j < M; j++) {
            RECT cell = { j * WIDTH, i * HEIGHT, (j + 1) * WIDTH, (i + 1) * HEIGHT };
            int type = map[i][j];
            FillRect(hdc, &cell, brushes[type]);
            FrameRect(hdc, &cell, (HBRUSH)GetStockObject(GRAY_BRUSH));
        }

    for (int i = 0; i < CELL_COUNT; i++)
        DeleteObject(brushes[i]);
}

static void drawLabel(HDC hdc, int x, int y, const WCHAR* label) {
    TextOutW(hdc, x, y, label, (int)wcslen(label));
}

void drawStats(HDC hdc) {
    // Явно выбираем Unicode-шрифт с поддержкой кириллицы.
    HFONT font = CreateFontW(
        -18, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, RUSSIAN_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
        DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    HGDIOBJ oldFont = font ? SelectObject(hdc, font) : NULL;
    int oldBkMode = SetBkMode(hdc, TRANSPARENT);

    WCHAR stats[160];
    swprintf_s(stats, _countof(stats),
        L"Шаги: %d    Энергия: %d    Золото: %d    Действия: %d",
        steps, energy, gold, actions);

    drawLabel(hdc, 12, N * HEIGHT + 12, stats);
    drawLabel(hdc, 12, N * HEIGHT + 40, gameMessage);

    // Постоянная подсказка в окне: игрок видит назначение каждой клавиши.
    drawLabel(hdc, 12, N * HEIGHT + 72, L"УПРАВЛЕНИЕ");
    drawLabel(hdc, 12, N * HEIGHT + 100, L"Стрелки — перемещение по полю");
    drawLabel(hdc, 12, N * HEIGHT + 125, L"L — поставить стену слева");
    drawLabel(hdc, 12, N * HEIGHT + 150, L"R — создать золото справа (от 10 энергии)");
    drawLabel(hdc, 12, N * HEIGHT + 175, L"U / D — разрушить стену сверху / снизу");
    drawLabel(hdc, 12, N * HEIGHT + 200, L"Y — сохранить игру");

    drawLabel(hdc, 475, N * HEIGHT + 100, L"Z — разрушить все стены справа в строке");
    drawLabel(hdc, 475, N * HEIGHT + 125, L"A — разрушить соседние стены");
    drawLabel(hdc, 475, N * HEIGHT + 150, L"O — разрушить стены в радиусе 2 клеток");
    drawLabel(hdc, 475, N * HEIGHT + 175, L"M — превратить смежные стены в золото");
    drawLabel(hdc, 475, N * HEIGHT + 200, L"H — загрузить игру");

    drawLabel(hdc, 12, N * HEIGHT + 236,
        L"Цвета: синий — игрок, чёрный — стена, жёлтый — золото, серый — свободная клетка.");
    drawLabel(hdc, 12, N * HEIGHT + 262,
        L"Попытка действия тратит 1 энергию. Подобранное золото даёт +5 энергии.");

    SetBkMode(hdc, oldBkMode);
    if (font) {
        SelectObject(hdc, oldFont);
        DeleteObject(font);
    }
}

static void movePlayer(int deltaRow, int deltaCol) {
    int row, col;
    if (!playerPosition(&row, &col))
        return;

    int nextRow = row + deltaRow;
    int nextCol = col + deltaCol;
    if (nextRow < 0 || nextRow >= N || nextCol < 0 || nextCol >= M) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Впереди граница поля. Дальше пройти нельзя.");
        return;
    }

    if (map[nextRow][nextCol] == WALL) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Впереди стена. Она преграждает путь.");
        return;
    }
    if (map[nextRow][nextCol] == GOLD) {
        gold++;
        wcscpy_s(gameMessage, _countof(gameMessage), L"Вы нашли золото! Энергия восполнится на 5 единиц.");
    } else {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Впереди свободная клетка. Вы сделали шаг.");
    }
    map[row][col] = EMPTY;
    map[nextRow][nextCol] = PLAYER;
    steps++;
}

void Left(void) { movePlayer(0, -1); }
void Right(void) { movePlayer(0, 1); }
void Up(void) { movePlayer(-1, 0); }
void Down(void) { movePlayer(1, 0); }

void InsertWallLeft(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    if (col == 0) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Слева граница поля.");
    } else if (map[row][col - 1] == EMPTY) {
        map[row][col - 1] = WALL;
        wcscpy_s(gameMessage, _countof(gameMessage), L"Слева появилась стена.");
    } else {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Слева уже есть препятствие или золото.");
    }
}

void InsertGoldRight(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    if (col == M - 1) {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Справа граница поля.");
    } else if (map[row][col + 1] == EMPTY) {
        map[row][col + 1] = GOLD;
        wcscpy_s(gameMessage, _countof(gameMessage), L"Справа появилось золото.");
    } else {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Справа клетка занята.");
    }
}

void DeleteWallUp(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    if (row > 0 && map[row - 1][col] == WALL) {
        map[row - 1][col] = EMPTY;
        wcscpy_s(gameMessage, _countof(gameMessage), L"Стена сверху разрушена.");
    } else {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Сверху нет стены, которую можно разрушить.");
    }
}

void DeleteWallDown(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    if (row < N - 1 && map[row + 1][col] == WALL) {
        map[row + 1][col] = EMPTY;
        wcscpy_s(gameMessage, _countof(gameMessage), L"Стена снизу разрушена.");
    } else {
        wcscpy_s(gameMessage, _countof(gameMessage), L"Снизу нет стены, которую можно разрушить.");
    }
}

void DeleteRightWalls(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    int count = 0;
    for (int j = col + 1; j < M; j++)
        if (map[row][j] == WALL) {
            map[row][j] = EMPTY;
            count++;
        }
    wcscpy_s(gameMessage, _countof(gameMessage),
        count ? L"Все стены справа в этой строке разрушены." : L"Справа в этой строке стен нет.");
}

void DeleteWallsNearby(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    int count = 0;
    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };
    for (int k = 0; k < 4; k++) {
        int r = row + dr[k], c = col + dc[k];
        if (r >= 0 && r < N && c >= 0 && c < M && map[r][c] == WALL) {
            map[r][c] = EMPTY;
            count++;
        }
    }
    wcscpy_s(gameMessage, _countof(gameMessage),
        count ? L"Соседние стены разрушены." : L"В соседних клетках нет стен.");
}

void DeleteWallsDist2(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    int count = 0;
    for (int i = row - 2; i <= row + 2; i++)
        for (int j = col - 2; j <= col + 2; j++)
            if (i >= 0 && i < N && j >= 0 && j < M && map[i][j] == WALL) {
                map[i][j] = EMPTY;
                count++;
            }
    wcscpy_s(gameMessage, _countof(gameMessage),
        count ? L"Стены на расстоянии до двух клеток разрушены." : L"Поблизости нет стен.");
}

static void turnWallToGold(int row, int col) {
    if (row < 0 || row >= N || col < 0 || col >= M || map[row][col] != WALL)
        return;
    map[row][col] = GOLD;
    turnWallToGold(row - 1, col);
    turnWallToGold(row + 1, col);
    turnWallToGold(row, col - 1);
    turnWallToGold(row, col + 1);
}

void MidasHand(void) {
    int row, col;
    if (!playerPosition(&row, &col)) return;
    const int dr[4] = { -1, 1, 0, 0 };
    const int dc[4] = { 0, 0, -1, 1 };
    int found = 0;
    for (int k = 0; k < 4; k++) {
        int r = row + dr[k], c = col + dc[k];
        if (r >= 0 && r < N && c >= 0 && c < M && map[r][c] == WALL) {
            turnWallToGold(r, c);
            found = 1;
        }
    }
    wcscpy_s(gameMessage, _countof(gameMessage),
        found ? L"Прикосновение Мидаса: соединённые стены стали золотом."
              : L"Рядом нет стены для превращения в золото.");
}
