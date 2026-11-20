#pragma once
#include <wtypes.h>

#define WIDTH 60
#define HEIGHT 40

#define N 10
#define M 15

extern int map[N][M];
extern int steps;
extern int gold;
extern int energy;
extern int actions;
extern WCHAR gameMessage[160];

void save();
void load();

void calculateEnergy();
void drawMap(HDC hdc);
void drawStats(HDC hdc);
void describeObstacle(int di, int dj);

void Left();
void Right();
void Up();
void Down();

void InsertWallLeft();
void InsertGoldRight();
void DeleteWallUp();
void DeleteWallDown();
void DeleteRightWalls();
void DeleteWallsNearby();
void DeleteWallsDist2();

void MidasHand();
