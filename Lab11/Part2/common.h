#pragma once
#include <windows.h>

#define WIDTH 60
#define HEIGHT 40
#define N 10
#define M 15

enum Cell { EMPTY, PLAYER, WALL, GOLD, CELL_COUNT };

extern int map[N][M];
extern int steps;
extern int gold;
extern int energy;
extern int actions;
extern WCHAR gameMessage[160];

int save(void);
int load(void);

void calculateEnergy(void);
void drawMap(HDC hdc);
void drawStats(HDC hdc);
void updateGameMessage(void);

void Left(void);
void Right(void);
void Up(void);
void Down(void);

void InsertWallLeft(void);
void InsertGoldRight(void);
void DeleteWallUp(void);
void DeleteWallDown(void);
void DeleteRightWalls(void);
void DeleteWallsNearby(void);
void DeleteWallsDist2(void);
void MidasHand(void);
