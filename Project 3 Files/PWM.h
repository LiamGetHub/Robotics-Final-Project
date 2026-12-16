#ifndef PWM_H
#define PWM_H

#include <stdint.h>
#include "tm4c123gh6pm_def.h"
#include "os_v2.h"

//.c
void Init_PWM(void);
void CrispInput(void);
void InputMembership(void);
uint8_t min(uint8_t u1, uint8_t u2);
uint8_t max(uint8_t u1, uint8_t u2);
void OutputMembership(void);
void CrispOutput(void);
void PWM0A_Duty(uint16_t duty);
void TIMER0A_Handler(void);
void Init_Timer0A(void);
	
#define TE 20
#define TD 20
#define TN 20

extern uint8_t Ts, T, Told;
extern int16_t  D, E;
extern uint8_t Fast, Ok, Slow, Down, Constant, Up;
extern uint8_t Increase, Same, Decrease;
extern int32_t dN, N, temp;

#endif
