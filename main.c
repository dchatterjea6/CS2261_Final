#include "gba.h"
#include "mode0.h"
#include "mode4.h"
#include "startscreen.h"
#include "winscreen.h"
#include "losescreen.h"
#include "instructions.h" 
#include "map.h"
#include "game.h"
#include "digitalSound.h"
#include "startSong.h"
#include "gameSound.h"
#include "gameSong.h"
#include "background.h"
#include "foreground.h"
#include "loseSound.h"
#include "analogSound.h"

void goToStart();
void start();
void goToInstructions();
void instructions();
void goToGame();
void game();
void goToPause();
void pause();
void goToWin();
void win();
void goToLose();
void lose();
void setupInterrupts();
void interruptHandler();

enum {START, INSTRUCTIONS, GAME, PAUSE, WIN, LOSE};
int state;

unsigned short buttons;
unsigned short oldButtons;

int pauseTimer = 0;

int main() {
    REG_DISPCTL = MODE(4) | BG_ENABLE(2) | DISP_BACKBUFFER;

    initSound();
    setupSounds(); 
    setupInterrupts(); 

    buttons = ~REG_BUTTONS & 0x03FF;
    oldButtons = 0;

    goToStart();

    while(1) {
        oldButtons = buttons;
        buttons = ~REG_BUTTONS & 0x03FF; 

        switch(state) {
            case START:        start();        break;
            case INSTRUCTIONS: instructions(); break;
            case GAME:         game();         break;
            case PAUSE:        pause();        break;
            case WIN:          win();          break;
            case LOSE:         lose();         break;
        }

        waitForVBlank();
    }
}

void goToStart() {
    REG_DISPCTL = 0; 

    REG_DISPCTL = MODE(4) | BG_ENABLE(2) | DISP_BACKBUFFER;
    
    REG_BG0HOFF = 0; REG_BG0VOFF = 0;
    REG_BG1HOFF = 0; REG_BG1VOFF = 0;
    REG_BG2HOFF = 0; REG_BG2VOFF = 0;

    DMANow(3, (void *)startscreenPal, BG_PALETTE, 256);
    drawFullscreenImage4(startscreenBitmap);
    
    if (!soundA.isPlaying || soundA.data != startSong_data || !soundA.looping) {
        stopSounds(); 
        playSoundA(startSong_data, startSong_length, 1); 
    }

    waitForVBlank();
    flipPages();
    state = START;
}

void start() {
    if (BUTTON_PRESSED(BUTTON_START)) {
        stopSounds(); 

        playSoundA(gameSong_data, gameSong_length, 1); 

        goToGame();
        return;
    }
    if (BUTTON_PRESSED(BUTTON_SELECT)) {
        goToInstructions();
        return;
    }
}

void goToInstructions() {
    REG_DISPCTL = MODE(0) | BG_ENABLE(2) | BG_ENABLE(3);

    DMANow(3, (void *)backgroundPal, BG_PALETTE, 256);

    REG_BG2CNT = BG_CHARBLOCK(1) | BG_SCREENBLOCK(28) | BG_SIZE_SMALL | BG_4BPP;
    DMANow(3, foregroundTiles, &CHARBLOCK[1], foregroundTilesLen / 2);
    DMANow(3, foregroundMap, &SCREENBLOCK[28], foregroundMapLen / 2);

    REG_BG3CNT = BG_CHARBLOCK(0) | BG_SCREENBLOCK(26) | BG_SIZE_SMALL | BG_4BPP;
    DMANow(3, backgroundTiles, &CHARBLOCK[0], backgroundTilesLen / 2);
    DMANow(3, backgroundMap, &SCREENBLOCK[26], backgroundMapLen / 2);

    state = INSTRUCTIONS;
}

void instructions() {
    pauseTimer++; 
    REG_BG2HOFF = -(pauseTimer / 12);
    REG_BG3HOFF = -(pauseTimer / 4);

    if (BUTTON_PRESSED(BUTTON_SELECT)) {
        pauseTimer = 0; 
        goToStart();
        return;
    }
}

void goToGame() {
    stopSounds(); 

    REG_DISPCTL = MODE(0) | BG_ENABLE(0) | BG_ENABLE(1) | BG_ENABLE(2) | SPRITE_ENABLE | SPRITE_MODE_2D;
    
    REG_BG0CNT = BG_CHARBLOCK(0) | BG_SCREENBLOCK(30) | BG_SIZE_TALL | BG_4BPP | (2);
    REG_BG0HOFF = 0;
    REG_BG0VOFF = 0;

    REG_BG1CNT = BG_CHARBLOCK(0) | BG_SCREENBLOCK(28) | BG_SIZE_SMALL | BG_4BPP | (0);
    REG_BG1HOFF = 0;
    REG_BG1VOFF = 0; 

    REG_BG2CNT = BG_CHARBLOCK(0) | BG_SCREENBLOCK(26) | BG_SIZE_SMALL | BG_4BPP | (1);
    REG_BG2HOFF = 0;
    REG_BG2VOFF = 0;

    DMANow(3, (void *)mapPal, BG_PALETTE, 256); 
    DMANow(3, (void *)mapTiles, &CHARBLOCK[0], mapTilesLen / 2);
    
    DMANow(3, (void *)mapMap, &SCREENBLOCK[30], mapMapLen / 2); 

    for (int i = 0; i < 1024; i++) {
        ((u16*)&SCREENBLOCK[28])[i] = 0; 
        ((u16*)&SCREENBLOCK[26])[i] = 0; 
    }

    playSoundA(gameSong_data, gameSong_length, 1); 

    initGame();
    state = GAME;
}

void game() {
    updateGame();
    drawGame();

    if (BUTTON_PRESSED(BUTTON_LSHOULDER)) {
        unlimitedAir = !unlimitedAir; 
        playAnalogSound(16);
    }

    if (BUTTON_PRESSED(BUTTON_UP) || BUTTON_PRESSED(BUTTON_DOWN) || 
        BUTTON_PRESSED(BUTTON_LEFT) || BUTTON_PRESSED(BUTTON_RIGHT)) {
        
        if (!soundA.isPlaying) {
            playSoundA(gameSong_data, gameSong_length, 1);
        }
    }

    if (BUTTON_PRESSED(BUTTON_B)) {
        goToPause();
        return;
    }
}

void goToPause() {
    REG_TM0CNT &= ~TIMER_ON; 
    REG_TM1CNT &= ~TIMER_ON; 

    state = PAUSE;
}

void pause() {
    if (BUTTON_PRESSED(BUTTON_B)) {
        REG_TM0CNT |= TIMER_ON;
        REG_TM1CNT |= TIMER_ON;

        state = GAME; 
    }
}

void goToWin() {
    stopSounds();
    REG_DISPCTL = MODE(4) | BG_ENABLE(2) | DISP_BACKBUFFER;
    DMANow(3, (void *)winscreenPal, BG_PALETTE, 256);
    drawFullscreenImage4(winscreenBitmap);
    waitForVBlank();
    flipPages();
    state = WIN;
}

void win() {
    if (BUTTON_PRESSED(BUTTON_START)) {
        goToStart();
        return;
    }
}

void goToLose() {
    stopSounds(); 
    
    playSoundA(loseSound_data, loseSound_length - 1000, 0); 

    REG_DISPCTL = MODE(4) | BG_ENABLE(2) | DISP_BACKBUFFER;
    DMANow(3, (void *)losescreenPal, BG_PALETTE, 256);
    drawFullscreenImage4(losescreenBitmap);
    
    waitForVBlank();
    flipPages();
    state = LOSE;
}

void lose() {
    if (BUTTON_PRESSED(BUTTON_START)) {
        stopSounds();
        goToStart();
        return;
    }
}

void setupInterrupts() {
    REG_IME = 0; 
    
    REG_INTERRUPT = interruptHandler;

    REG_IE |= 1; 
    REG_IF = 1;

    REG_IME = 1; 
}

void interruptHandler() {
    REG_IME = 0;

    if (REG_IF & IRQ_VBLANK) { 
        
        if (soundA.isPlaying) {
            soundA.vBlankCount++;
            
            if (soundA.vBlankCount >= (soundA.durationInVBlanks - 1)) {
                if (soundA.looping) {
                    REG_TM0CNT = 0; 
                    DMA[1].ctrl = 0;

                    soundA.vBlankCount = 0;
                    playSoundA(soundA.data, soundA.dataLength, soundA.looping);
                    
                } else {
                    soundA.isPlaying = 0;
                    REG_TM0CNT = 0; 
                    DMA[1].ctrl = 0;

                    REG_SOUNDCNT_H &= ~DSA_FIFO_RESET;
                    REG_SOUNDCNT_H |= DSA_FIFO_RESET;
}
            }
        }
        
        if (soundB.isPlaying) {
            soundB.vBlankCount++;
            
            if (soundB.vBlankCount >= (soundB.durationInVBlanks - 1)) {
                if (soundB.looping) {
                    REG_TM1CNT = 0;
                    DMA[2].ctrl = 0;
                    
                    soundB.vBlankCount = 0;
                    playSoundB(soundB.data, soundB.dataLength, soundB.looping);
                    
                } else {
                    soundB.isPlaying = 0;
                    REG_TM1CNT = 0;
                    DMA[2].ctrl = 0;

                    REG_SOUNDCNT_H &= ~DSA_FIFO_RESET;
                    REG_SOUNDCNT_H |= DSA_FIFO_RESET;
                }
            }
        }

        REG_IF = IRQ_VBLANK;
    }

    REG_IME = 1;
}