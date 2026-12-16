#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include "tm4c123gh6pm_def.h"
#include "os_v2.h"

// ADC sample buffer size
#define ADC_SAMPLE_COUNT 100

extern volatile int32_t Avg_Volt;
// Initialize ADC GPIO pins
void ADC_Init(void);

// Read the 8-bit ADC value
int8_t ADC_Read(void);

// Add a sample to the average calculation
void ADC_addSample(int sample);

// Get average voltage in millivolts
int32_t ADC_GetAverageVoltage(void);

void TIMER1A_Handler(void);
void Init_Timer1A(void);

#endif
