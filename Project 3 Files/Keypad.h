#ifndef KEYPAD_H
#define KEYPAD_H

#include <stdint.h>
#include "tm4c123gh6pm_def.h"
#include "os_v2.h"

//Keypad.s
void Init_Keypad();
void Read_Key();
void Delay1ms();

extern volatile uint32_t Key_ASCII;

//Keypad.c
uint32_t ReadRows(uint32_t col);
void WaitForRelease(char k);

#endif
