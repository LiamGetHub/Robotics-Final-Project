#include "ADC.h"
#include <stdint.h>
#include "tm4c123gh6pm_def.h"

#define ADC_SAMPLE_COUNT 100
#define ADC_RC   (*((volatile uint32_t *)0x40006200))
#define ADC_WAIT_LOOPS 40   
#define ADC_BUSY_START_TIMEOUT  20      // about 8 us for BUSY to go low after the edge
#define ADC_BUSY_DONE_TIMEOUT   250     // about 100 us; longer than any conversion

volatile int32_t value[ADC_SAMPLE_COUNT] = {0};
volatile int32_t sampleCount = 0;
int32_t currentIndex = 0;
volatile int32_t runningSum   = 0; 
volatile int8_t raw = 0;
volatile int32_t Avg_Volt;
int32_t sample;

// Initialize ADC
void ADC_Init(void)
{
    SYSCTL_RCGCGPIO_R |= 0x17;                     // Ports A, B, E ,C
    while((SYSCTL_PRGPIO_R & 0x17) != 0x17){}       // wait until all are ready

    GPIO_PORTA_DIR_R &= ~0xC0;                      // INPUTS: PA6, PA7
    GPIO_PORTB_DIR_R &= ~0x3C;                      // INPUTS: PB2-PB5
    GPIO_PORTE_DIR_R &= ~0x0E;                      // INPUTS: PE2, PE3
							
	GPIO_PORTC_DIR_R |= 0x80;
		
    GPIO_PORTA_DEN_R |= 0xC0;
    GPIO_PORTB_DEN_R |= 0x3C;
    GPIO_PORTE_DEN_R |= 0x0E;
			
	GPIO_PORTC_DEN_R |= 0x80;
		
	 GPIO_PORTC_DATA_R |= 0x80;
}


int8_t ADC_Read(void) {
	uint8_t PortA_Data;
	uint8_t PortB_Data;
	uint8_t PortE_Data;
	
	//lower r/c pin
	GPIO_PORTC_DATA_R &= ~0x80;
	
	//add counter for ~10 clock cycles
	for(volatile int i = 0; i < 10; i++);
	
	//raise signal agian
	GPIO_PORTC_DATA_R |= 0x80;
	
	//monitor busy wieght 1=done, new sample ready; 0 is busy
	while((GPIO_PORTE_DATA_R&0x02)); //wait low
	
	
	while(!(GPIO_PORTE_DATA_R&0x02)); //wait high
		
	//get voltage
    PortA_Data = (GPIO_PORTA_DATA_R & 0xC0);   //11000000
    PortB_Data = (GPIO_PORTB_DATA_R & 0X3C);	 //00111100
    PortE_Data = ((GPIO_PORTE_DATA_R & 0x0C) >> 2);  //0000 1100 >> 0000 0011
  
	//cumulitive voltage
    raw = PortA_Data | PortB_Data | PortE_Data;
  

	return raw;		 

}

/*
//read the data from pins PA7-PA6-PB5-PB4-PB3-PB2-PE3-PE2 where left is MSB
int8_t ADC_Read(void) {
	uint8_t PortA_Data;
	uint8_t PortB_Data;
	uint8_t PortE_Data;
	//lower r/c pin
	GPIO_PORTC_DATA_R &= ~0x80;
	//add counter for ~10 clock cycles
	for(volatile int i = 0; i < 20; i++);
	//raise signal agian
	GPIO_PORTC_DATA_R |= 0x80;
	//monitor busy wieght 1=done, new sample ready; 0 is busy
	while((GPIO_PORTE_DATA_R&0x02)); //wait low
	
	while(!(GPIO_PORTE_DATA_R&0x02)); //wait high
		
	//get voltage
    PortA_Data = (GPIO_PORTA_DATA_R & 0xC0);   //11000000
    PortB_Data = (GPIO_PORTB_DATA_R & 0X3C);	 //00111100
    PortE_Data = ((GPIO_PORTE_DATA_R & 0x0C) >> 2);  //0000 1100 >> 0000 0011
  
	//cumulitive voltage
    raw = PortA_Data | PortB_Data | PortE_Data;
  

	return raw;		 

}*/

// Get average voltage in millivolts
int32_t ADC_GetAverageVoltage(void){
    
	int32_t avgVolt = (sample * 10000) / (1280);
	
    return avgVolt;
}


void Init_Timer1A(void){
    SYSCTL_RCGCTIMER_R |= 0x02;                  // Timer1 clock
    while((SYSCTL_PRTIMER_R & 0x02) == 0){}
    TIMER1_CTL_R  = 0;
    TIMER1_CFG_R  = 0;
    TIMER1_TAMR_R = 0x02;                        // periodic
    TIMER1_TAILR_R = 1600 - 1;                   // 100 us at 16 MHz
    TIMER1_ICR_R  = 0x01;
    TIMER1_IMR_R  = 0x01;
    NVIC_PRI5_R = (NVIC_PRI5_R & 0xFFFF1FFF) | 0x00002000;   // IRQ 21, priority 1
    NVIC_EN0_R  = 1 << 21;
    TIMER1_CTL_R  = 0x01;
		
}

void TIMER1A_Handler(void){
	if(sampleCount >= 99){
		sampleCount = 0;
		Avg_Volt = ADC_GetAverageVoltage();
		sample = 0;
	}
	
	sampleCount++;
	sample += ADC_Read();
	
	TIMER1_ICR_R = 0x01;
}

