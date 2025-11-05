#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "main.h"

void display_init(void);
void displayLED_RED(int isOn, int index);
void displayLED_YELLOW(int isOn, int index);
void displayLED_GREEN(int isOn, int index);

void displayLED7SEG_MODE(int number);
void displayLED7SEG_LEFT(int number);
void displayLED7SEG_TOP(int number);

void displayMode2_Red(void);
void displayMode3_Yellow(void);
void displayMode4_Green(void);
void displayNormalMode(void);

#endif
