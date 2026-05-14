#include "gba.h"
#include "mode0.h"
#include "game.h"
#include "sprites.h"
#include "spritesheet.h"
#include "collisionmap.h"
#include "analogSound.h"
#include <stdlib.h>

PENGUIN pip;
WALTER walter;
JELLYFISH jellies[JELLYCOUNT];
COIN coins[COINCOUNT];
FISH fishes[FISHCOUNT];
CHEST chest;
AIRTANK airTanks[AIRTANKCOUNT];

int vOff = 0;
int gameTimer = 0;
int unlimitedAir = 0;

int airTimer;

unsigned char colorAt(int x, int y) {
    return ((unsigned char *)collisionmapBitmap)[OFFSET(x, y, 256)];
}

void initGame() {
    pip.x = 20;
    pip.y = 20; 
    pip.xVel = 1;
    pip.yVel = 1;
    pip.width = 24;
    pip.height = 12;
    pip.coinsCollected = 0;
    pip.aniCounter = 0;
    pip.curFrame = 0;
    pip.numFrames = 3;
    pip.direction = 1;

    // Jellyfish locations
    jellies[0].x = 60; jellies[0].y = 80;
    jellies[1].x = 140; jellies[1].y = 240; 
    jellies[2].x = 200; jellies[2].y = 400;

    for (int i = 0; i < JELLYCOUNT; i++) {
        jellies[i].startY = jellies[i].y;
        jellies[i].yVel = 1; 
        jellies[i].width = 8;
        jellies[i].height = 8;
        jellies[i].active = 1;
    }

    // Random coins
    for (int i = 0; i < COINCOUNT; i++) {
        int validSpawn = 0;
        while (!validSpawn) {
            coins[i].x = rand() % 220 + 10;
            coins[i].y = rand() % 440 + 40;
            if (colorAt(coins[i].x + 4, coins[i].y + 4) == 1) {
                validSpawn = 1;
            }
        }
        coins[i].width = 8;
        coins[i].height = 8;
        coins[i].active = 1;
    }

    // Fish locations
    fishes[0].x = 100; fishes[0].y = 150;
    fishes[1].x = 180; fishes[1].y = 350;
    fishes[2].x = 40; fishes[2].y = 450;

    for (int i = 0; i < FISHCOUNT; i++) {
        fishes[i].startX = fishes[i].x;
        fishes[i].xVel = 1;
        fishes[i].width = 16;
        fishes[i].height = 8;
        fishes[i].active = 1;
    }

    for (int i = 0; i < AIRTANKCOUNT; i++) {
    int validSpawn = 0;
    while (!validSpawn) {
        airTanks[i].x = rand() % 220 + 10;
        airTanks[i].y = rand() % 440 + 40;
        if (colorAt(airTanks[i].x + 4, airTanks[i].y + 4) == 1) {
            validSpawn = 1;
        }
    }
    airTanks[i].width = 8;
    airTanks[i].height = 8;
    airTanks[i].active = 1;
}

    // Walter
    walter.x = -32;
    walter.y = 130;
    walter.xVel = 2;
    walter.width = 24;
    walter.height = 12;
    walter.curFrame = 0;
    walter.aniCounter = 0;
    walter.numFrames = 3;
    walter.active = 0;

    chest.x = 20;
    chest.y = 490;
    chest.width = 8;
    chest.height = 8;
    chest.active = 1;

    airTimer = 600;

    DMANow(3, spritesheetPal, SPRITE_PAL, 256);
    DMANow(3, spritesheetTiles, &CHARBLOCK[4], spritesheetTilesLen / 2);
    hideSprites();
}

void updateGame() {
    int isMoving = 0;

    if (!unlimitedAir) {
        if (airTimer > 0) {
            airTimer--;
        } else {
            goToLose();
            return;
        }
    } else {
        airTimer = 600;
    }

    if (airTimer > 0) {
        airTimer--;
    } else {
        goToLose();
        return;
    }

    if (!BUTTON_HELD(BUTTON_DOWN) && pip.y > 20) {
        if (gameTimer % 4 == 0) {
            if (colorAt(pip.x + 4, pip.y - 1) == 1) {
                pip.y--;
            }
        }
    }

    if (BUTTON_HELD(BUTTON_LEFT) && pip.x > 0) {
        if (colorAt(pip.x + 4 - pip.xVel, pip.y + 2) == 1 && colorAt(pip.x + 4 - pip.xVel, pip.y + pip.height - 2) == 1) {
            pip.x -= pip.xVel; isMoving = 1; pip.direction = 0;
        }
    }
    if (BUTTON_HELD(BUTTON_RIGHT) && pip.x < 256 - 32) {
        int rightEdge = pip.x + pip.width + 4; 
        if (colorAt(rightEdge + pip.xVel, pip.y + 2) == 1 && colorAt(rightEdge + pip.xVel, pip.y + pip.height - 2) == 1) {
            pip.x += pip.xVel; isMoving = 1; pip.direction = 1;
        }
    }
    if (BUTTON_HELD(BUTTON_UP) && pip.y > 0) {
        if (colorAt(pip.x + 4, pip.y - pip.yVel) == 1 && colorAt(pip.x + pip.width + 4 - 1, pip.y - pip.yVel) == 1) {
            pip.y -= pip.yVel; isMoving = 1; pip.direction = 2;
        }
    }
    if (BUTTON_HELD(BUTTON_DOWN) && pip.y < 512 - 16) {
        if (colorAt(pip.x + 4, pip.y + pip.height + pip.yVel - 1) == 1 && colorAt(pip.x + pip.width + 4 - 1, pip.y + pip.height + pip.yVel - 1) == 1) {
            pip.y += pip.yVel; isMoving = 1; pip.direction = 3;
        }
    }

    if (isMoving) {
        pip.aniCounter++;
        if (pip.aniCounter % 20 == 0) pip.curFrame = (pip.curFrame + 1) % pip.numFrames;
    } else {
        pip.curFrame = 0; pip.aniCounter = 0;
    }

    vOff = pip.y - (SCREENHEIGHT / 2) + (pip.height / 2);
    if (vOff < 0) vOff = 0;
    if (vOff > 512 - SCREENHEIGHT) vOff = 512 - SCREENHEIGHT;

    gameTimer++;

    for (int i = 0; i < JELLYCOUNT; i++) {
        if (jellies[i].active) {
            if (gameTimer % 3 == 0) {
                int nextY = jellies[i].y + jellies[i].yVel;
                if (colorAt(jellies[i].x, nextY) == 1 && nextY < jellies[i].startY + 20 && nextY > jellies[i].startY - 20) {
                    jellies[i].y = nextY;
                } else jellies[i].yVel *= -1;
            }
            if (collision(pip.x + 4, pip.y, pip.width, pip.height, jellies[i].x, jellies[i].y, jellies[i].width, jellies[i].height)) goToLose();
        }
    }

    for (int i = 0; i < FISHCOUNT; i++) {
        if (fishes[i].active) {
            if (gameTimer % 4 == 0) {
                int nextX = fishes[i].x + fishes[i].xVel;
                if (colorAt(nextX, fishes[i].y) == 1 && nextX < fishes[i].startX + 30 && nextX > fishes[i].startX - 30) {
                    fishes[i].x = nextX;
                } else fishes[i].xVel *= -1;
            }
            if (collision(pip.x + 4, pip.y, pip.width, pip.height, fishes[i].x, fishes[i].y, fishes[i].width, fishes[i].height)) goToLose(); 
        }
    }

    for (int i = 0; i < AIRTANKCOUNT; i++) {
    if (airTanks[i].active && collision(pip.x + 4, pip.y, pip.width, pip.height, airTanks[i].x, airTanks[i].y, airTanks[i].width, airTanks[i].height)) {
        airTanks[i].active = 0;
        
        airTimer += 400;
        
        if (airTimer > 600) airTimer = 600; 
        
        playAnalogSound(11);
    }
}

    for (int i = 0; i < COINCOUNT; i++) {
        if (coins[i].active && collision(pip.x + 4, pip.y, pip.width, pip.height, coins[i].x, coins[i].y, coins[i].width, coins[i].height)) {
            coins[i].active = 0;
            pip.coinsCollected++;
            
            if (pip.coinsCollected % 3 == 0) {
                walter.active = 1;
                walter.x = -32; 
                walter.y = pip.y; 
                playAnalogSound(8); 
            }
        }
    }

    if (walter.active) {
        walter.x += walter.xVel;
        walter.aniCounter++;
        if (walter.aniCounter % 15 == 0) {
            walter.curFrame = (walter.curFrame + 1) % walter.numFrames;
        }
        if (walter.x > 272) {
            walter.active = 0;
            walter.x = -32; 
        }
        if (collision(pip.x + 4, pip.y, pip.width, pip.height, walter.x + 4, walter.y, walter.width, walter.height)) {
            goToLose();
            return;
        }
        setWaterPalette(RGB(0, 5, 10), RGB(0, 10, 20), RGB(5, 15, 25));
    } else {
        setWaterPalette(RGB(10, 20, 31), RGB(15, 25, 31), RGB(20, 30, 31));
    }

    int hudX = 1;
    int hudY = 1;
    int airY = 2;

    for (int i = 0; i < COINCOUNT; i++) {
        if (pip.coinsCollected >= (i + 1)) {
            setMapTile((hudX + i) * 8, hudY * 8, 2); 
        } else {
            setMapTile((hudX + i) * 8, hudY * 8, 5); 
        }

        if (airTimer >= (i + 1) * 60) {
            setAirTile((hudX + i) * 8, airY * 8, 13); 
        } else {
            setAirTile((hudX + i) * 8, airY * 8, 5); 
        }
    }

    if (pip.coinsCollected >= COINCOUNT) {
        if (collision(pip.x + 4, pip.y, pip.width, pip.height, chest.x, chest.y, chest.width, chest.height)) goToWin();
    }
}

void drawPlayer() {
    u16 a0 = ATTR0_Y(pip.y - vOff) | ATTR0_4BPP | ATTR0_WIDE;
    u16 a1 = ATTR1_X(pip.x) | ATTR1_MEDIUM;
    int tileID = pip.curFrame * 64;

    if (pip.direction == 0) {
        a1 |= ATTR1_HFLIP;
    } 

    shadowOAM[0].attr0 = a0;
    shadowOAM[0].attr1 = a1;
    shadowOAM[0].attr2 = ATTR2_TILEID(tileID, 0);
}

void drawGame() {
    REG_BG0VOFF = vOff;
    hideSprites();

    drawPlayer(); 

    for (int i = 0; i < JELLYCOUNT; i++) {
        int index = 1 + i; 
        if (jellies[i].active) {
            int screenY = jellies[i].y - vOff;
            if (screenY >= -8 && screenY < SCREENHEIGHT) {
                shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_SQUARE;
                shadowOAM[index].attr1 = ATTR1_X(jellies[i].x) | ATTR1_TINY;
                shadowOAM[index].attr2 = ATTR2_TILEID(4, 0);
            }
        }
    }

    if (walter.active) {
        int screenY = walter.y - vOff;
        if (screenY >= -16 && screenY < SCREENHEIGHT) {
            int index = 60; 
            shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_WIDE;
            shadowOAM[index].attr1 = ATTR1_X(walter.x) | ATTR1_MEDIUM;
            int walterTile = 5 + (walter.curFrame * 64);
            shadowOAM[index].attr2 = ATTR2_TILEID(walterTile, 0);
        }
    }

    for (int i = 0; i < COINCOUNT; i++) {
        int index = 1 + JELLYCOUNT + i;
        if (coins[i].active) {
            int screenY = coins[i].y - vOff;
            if (screenY >= -8 && screenY < SCREENHEIGHT) {
                shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_SQUARE;
                shadowOAM[index].attr1 = ATTR1_X(coins[i].x) | ATTR1_TINY;
                shadowOAM[index].attr2 = ATTR2_TILEID(68, 0);
            }
        }
    }

    for (int i = 0; i < FISHCOUNT; i++) {
        int index = 1 + JELLYCOUNT + COINCOUNT + i;
        if (fishes[i].active) {
            int screenY = fishes[i].y - vOff;
            if (screenY >= -8 && screenY < SCREENHEIGHT) {
                shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_WIDE;
                shadowOAM[index].attr1 = ATTR1_X(fishes[i].x) | ATTR1_SMALL;
                shadowOAM[index].attr2 = ATTR2_TILEID(9, 0);
                if (fishes[i].xVel > 0) shadowOAM[index].attr1 |= ATTR1_HFLIP;
            }
        }
    }

    if (chest.active) {
        int screenY = chest.y - vOff;
        if (screenY >= -16 && screenY < SCREENHEIGHT) {
            int index = 1 + JELLYCOUNT + COINCOUNT + FISHCOUNT; 
            shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_SQUARE;
            shadowOAM[index].attr1 = ATTR1_X(chest.x) | ATTR1_SMALL;
            shadowOAM[index].attr2 = ATTR2_TILEID(18, 0);
        }
    }

    for (int i = 0; i < AIRTANKCOUNT; i++) {
    int index = 80 + i;
    if (airTanks[i].active) {
        int screenY = airTanks[i].y - vOff;
        if (screenY >= -8 && screenY < SCREENHEIGHT) {
            shadowOAM[index].attr0 = ATTR0_Y(screenY) | ATTR0_4BPP | ATTR0_SQUARE;
            shadowOAM[index].attr1 = ATTR1_X(airTanks[i].x) | ATTR1_TINY;
            shadowOAM[index].attr2 = ATTR2_TILEID(192 % 32, 192 / 32); 
        } else {
            shadowOAM[index].attr0 = ATTR0_HIDE;
        }
    } else {
        shadowOAM[index].attr0 = ATTR0_HIDE;
    }
}

    DMANow(3, shadowOAM, OAM, 128 * 4);
}

void setWaterPalette(unsigned short color0, unsigned short color2, unsigned short color4) {
    BG_PALETTE[0] = color0;
    BG_PALETTE[2] = color2;
    BG_PALETTE[4] = color4;
}

void setMapTile(int x, int y, unsigned short tileID) {
    int tileX = x / 8;
    int tileY = y / 8;

    u16* sb28 = (u16*)&SCREENBLOCK[28];
    
    sb28[OFFSET(tileX, tileY, 32)] = tileID;
}

void setAirTile(int x, int y, unsigned short tileID) {
    u16* sb26 = (u16*)&SCREENBLOCK[26];
    sb26[OFFSET(x / 8, y / 8, 32)] = tileID;
}