#ifndef LCD_H
#define LCD_H

#include <stdint.h>
#include "tm4c123gh6pm_def.h"
#include "os_v2.h"

//From LCD.s
void Delay1ms();
void Delay10us();
void Set_Position();
void Display_Msg();
void Display_Char();
void Init_Clock();
void Init_LCD();
void Init_LCD_Ports();
void Config_LCD();

//From LCD.c
void IntToStr(uint32_t n, char *buf);

#endif
