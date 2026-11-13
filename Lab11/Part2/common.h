#pragma once
#include <wtypes.h>

#define WIDTH 30
#define HEIGHT 20

#define N 10
#define M 15

int map[N][M];
int steps;
int gold;
int energy;
int actions;

extern int map[N][M];
extern int steps;
extern int gold;
extern int energy;
extern int actions;

void save();
void load();

void calculateEnergy();
void drawMap(HDC hdc);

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
void doMidasHand(int i, int j);