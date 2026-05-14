#ifndef GAME_H
#define GAME_H

#include "gba.h"
#include "collisionmap.h"

#define MAPWIDTH 512
#define MAPHEIGHT 256
#define JELLYCOUNT 3
#define COINCOUNT 10
#define FISHCOUNT 3
#define AIRTANKCOUNT 8

#define WATER_COLOR_NORMAL COLOR(10, 20, 31)
#define WATER_COLOR_DARK   COLOR(5, 10, 15)

#define MAX_AIR 1000

void initGame();
void updateGame();
void drawPlayer();
void drawGame();
void updateWalter();


void goToStart();
void goToGame();
void goToPause();
void goToWin();
void goToLose();

typedef struct {
    int x;
    int y;
    int xVel;
    int yVel;
    int width;
    int height;
    int aniCounter;
    int aniState;
    int curFrame;
    int numFrames;
    int direction;
    int air;
    int coinsCollected;
} PENGUIN;

typedef struct {
    int x;
    int y;
    int startX;
    int xVel;
    int curFrame;
    int aniCounter;
    int numFrames;
    int width;
    int height;
    int active;
} WALTER;

typedef struct {
    int x;
    int y;
    int startY;
    int xVel;
    int yVel;
    int width;
    int height;
    int active;
} JELLYFISH;

typedef struct {
    int x;
    int y;
    int startX;
    int xVel;
    int width;
    int height;
    int active;
} FISH;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int active;
} COIN;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int active;
} CHEST;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    int active;
} AIRTANK;

void setWaterPalette(unsigned short color0, unsigned short color2, unsigned short color4);
void setMapTile(int x, int y, unsigned short tileID);
void setAirTile(int x, int y, unsigned short tileID);

extern PENGUIN pip;
extern JELLYFISH jellies[JELLYCOUNT];
extern FISH fishes[FISHCOUNT];
extern COIN coins[COINCOUNT];
extern CHEST chest;
extern WALTER walter;
extern int walterActive;
extern int coinsCollected;
extern int airTimer;
extern AIRTANK airTanks[AIRTANKCOUNT];
extern int unlimitedAir;

#endif