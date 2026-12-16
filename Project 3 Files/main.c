//Main File for Project 3 DC motor controller

#include <stdint.h>
#include "tm4c123gh6pm_def.h"
#include "os_v2.h"
#include "LCD.h"
#include "Keypad.h"
#include "PWM.h"
#include "ADC.h"
#include "Voltage2RPM.h"

#define TIMESLICE               32000 // thread switch time in system time units
																			// clock frequency is 16 MHz, switching time is 2ms	

//Threads
void displayThread(void);
void Keypad_Thread(void);
void ADC_Thread(void);
void PWM_Thread(void);


extern int32_t ASCII2Hex(uint8_t R0);

volatile uint32_t Key_ASCII = 0;

volatile uint32_t Set_RPM = 0;      
volatile uint32_t Entry_RPM = 0;
volatile uint32_t Real_RPM = 0;
volatile int Fake_RPM;


//ADC
void ADC_Thread(){
	while(1) {

		//convert avg voltage to rpm
		Real_RPM = Current_speed(Avg_Volt);
		
		//every 10ms
		OS_Sleep(5);
	}
}

// PWM Update screan values
void PWM_Thread(void){
    uint32_t lastSet = 0xFFFFFFFF;
    while(1){
		uint32_t s = Set_RPM;
		uint32_t r = Real_RPM;
		
		if(r > 2400) r = 2400;
		
        Ts = (uint8_t)((s * 255) / 240);
        T  = (uint8_t)((r * 255) / 2400);                          // TEMPORARY: zero error

        if(s != lastSet){                  // new setpoint: jump N to the matching duty
            N = (s * 2500) / 2400;         // 2400 RPM -> 2500 (100%), 1200 -> 1250 (50%)
            lastSet = s;
        }
		OS_Sleep(5);
    }
}

//Keypad
void Keypad_Thread(void){
	while(1){
		//Read keypad input
		Read_Key();
		
		char k = (char)Key_ASCII;
			
		//Submit numbers to RPM	
		if(k >= '0' && k <= '9'){
            if(Entry_RPM < 10000){ //overflow                  
                Entry_RPM = Entry_RPM*10 + (k - '0');
            }
        }
		//Submit RPM to Outside
		else if(k == '#'){                          
            uint32_t r = Entry_RPM;
            if(r > 2400) r = 2400;
            if(r > 0 && r < 400) r = 400;
            Set_RPM = r;
            Entry_RPM = 0;
        }
		
		WaitForRelease(k);
	} // A, B, C, D, * ignored
}

//LCD
void displayThread(void){
	char buf[11];
	uint32_t lastEntry = 0xFFFFFFFF;            
    uint32_t lastSet   = 0xFFFFFFFF;
    uint32_t lastCur   = 0xFFFFFFFF;
	//for testing
	
	Set_Position(0x00);
	Display_Msg("Input RPM: ");
	Set_Position(0x40);
	Display_Msg("T: ");
	Set_Position(0x48);
	Display_Msg(" C: ");
	
	while(1) {
		uint32_t e = Entry_RPM; //Update screen only if there is a change
		uint32_t s = Set_RPM;
		uint32_t c = Real_RPM;
		if(e != lastEntry){
			//next free space at 0x0a to 0x0f
			Set_Position(0x0A);//Clear
			Display_Msg("     ");
			Set_Position(0x0A);
			IntToStr(Entry_RPM, buf); //Write
			Display_Msg(buf);
			lastEntry = e;
		}
		
		if(s != lastSet){
			//next free space 0x43 to 0x47
			Set_Position(0x43);//Clear
			Display_Msg("    ");
			Set_Position(0x43);
			IntToStr(Set_RPM, buf); //Write
			Display_Msg(buf);
			lastSet = s;
		}
			
		if(c != lastCur){
			Set_Position(0x4c);//Clear
			Display_Msg("    ");
			Set_Position(0x4c);
			IntToStr(c, buf); //Write
			Display_Msg(buf);
			lastCur = c;
		}
		
		OS_Sleep(1);   
	}
}


//MAIN
int main(){
	ADC_Init();
	OS_FIFO_Init();
    OS_Init();          
    Init_LCD_Ports();   
    Init_LCD();
    Init_Keypad();
	ADC_Init();	
	Init_Timer0A();
	Init_Timer1A();
    Init_PWM();
		
	OS_AddThreads(&displayThread, &Keypad_Thread, &ADC_Thread, &PWM_Thread);
    OS_Launch(TIMESLICE);
}


