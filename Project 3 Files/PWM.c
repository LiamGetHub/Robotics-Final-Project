
#include "PWM.h"


//PWM Config
void Init_PWM(void){
	SYSCTL_RCGCPWM_R |= 0x02;
	SYSCTL_RCGCGPIO_R |= 0x22;
	while ((SYSCTL_RCGCGPIO_R & 0x22) == 0) {}
	while((SYSCTL_PRPWM_R  	  & 0x02) == 0) {}
	
	GPIO_PORTF_AFSEL_R |= 0x04;
	GPIO_PORTF_PCTL_R = (GPIO_PORTF_PCTL_R & 0xFFFFF0FF) | 0x000000500;
	GPIO_PORTF_AMSEL_R &= ~0X04;
	GPIO_PORTF_DEN_R |= 0X04;
		
	SYSCTL_RCC_R = (SYSCTL_RCC_R & ~0x000E0000) | 0x00100000 | 0x000A0000;
		
	PWM1_3_CTL_R &= 0x00;
	PWM1_3_GENA_R = 0XC8;
	PWM1_3_LOAD_R = 2500 - 1;
	PWM1_3_CMPA_R = 1250 - 1;
	PWM1_3_CTL_R |= 0x01;
	PWM1_ENABLE_R |= 0X40;
		
   GPIO_PORTB_DIR_R |= 0x03;
   GPIO_PORTB_DEN_R |= 0x03;

	// Set direction
   GPIO_PORTB_DATA_R |= 0x01;
   GPIO_PORTB_DATA_R &= ~0x02;
}

//PWM Controller

//Obtaining Crisp Input
uint8_t Ts; 	//Desired Speed
uint8_t T;  	//Actual Speed
uint8_t Told; 	//Previous Speed
int16_t D;		//Change in Speed
int16_t E;		//Error in Speed

//Input Fuzzification
uint8_t Fast, Ok, Slow;
uint8_t Down, Constant, Up;
uint8_t Increase, Same, Decrease;


//Defuzzification Outputs
int32_t dN;
int32_t N = 0;
int32_t temp;

//Obtaining Crisp Input
void CrispInput(void){
	E = Ts - T;
	D = T - Told;
	Told = T;
}

//Input Fuzzification
void InputMembership(void){
	if(E <= -TE) {
		Fast = 255;
		Ok = 0;
		Slow = 0;
	} else if(E < 0) {
		Fast = (255*(-E))/TE;
		Ok = 255-Fast;
		Slow = 0;
	} else if(E < TE) {
		Fast = 0;
		Slow = (255*E)/TE;
		Ok = 255-Slow;
	} else {
		Fast = 0;
		Ok = 0;
		Slow = 255;
	}
	
	if(D <= -TD) {
		Down = 255;
		Constant = 0;
		Up = 0;
	} else if(D < 0) {
		Down = (255*(-D))/TD;
		Constant = 255-Down;
		Up = 0;
	} else if(D < TD) {
		Down = 0;
		Up = (255*D)/TD;
		Constant = 255-Up;
	} else {
		Down = 0;
		Constant = 0;
		Up = 255;
	}
}

//Output Fuzzification
uint8_t static min(uint8_t u1, uint8_t u2){
	if(u1 > u2){
		return u2;
	} else {
		return u1;
	}
}

uint8_t static max(uint8_t u1, uint8_t u2){
	if(u1 > u2){
		return u1;
	} else {
		return u2;
	}
}

void OutputMembership(void){
	Same = min(Ok, Constant);
	Decrease = min(Ok, Up);
	Decrease = max(Decrease, min(Fast, Constant));
	Decrease = max(Decrease, min(Fast, Up));
	Increase = min(Ok, Down);
	Increase = max(Increase, min(Slow, Constant));
	Increase = max(Increase, min(Slow, Down));
}

//Defuzzification Outputs
void CrispOutput(void){
	dN = (TN * (Increase - Decrease))/(Decrease+Same+Increase);
}

void PWM0A_Duty(uint16_t duty){
	if (duty == 0)
	PWM1_ENABLE_R &= ~0x40;
	else {
	PWM1_3_CMPA_R = duty - 1;
	PWM1_ENABLE_R |= 0x40;
	}
}

void Init_Timer0A(void){
    SYSCTL_RCGCTIMER_R |= 0x01;
    while ((SYSCTL_PRTIMER_R & 0x01) == 0) {}
    TIMER0_CTL_R = 0;
    TIMER0_CFG_R = 0;
    TIMER0_TAMR_R = 0x02;            // periodic
    TIMER0_TAILR_R = 160000 - 1;     // 10 ms at 16 MHz (try 50-100 ms if it is jittery)
    TIMER0_ICR_R = 0x01;
    TIMER0_IMR_R = 0x01;
    NVIC_PRI4_R = (NVIC_PRI4_R & 0x1FFFFFFF) | 0x40000000;
    NVIC_EN0_R = 1 << 19;
    TIMER0_CTL_R = 0x01;
}


void TIMER0A_Handler(void){
	CrispInput(); 			//Calculate E, D, and new Told
	InputMembership(); 		//Set Fast, Slow, Ok - Down, Up, Constant
	OutputMembership();		//Set Increase, Decrease, Same
	CrispOutput();			//Set dN
	temp = N + dN;
	if(temp > 2500){
			temp = 2500;
	} 
	if(temp < 0) {
		temp = 0; 
	}
	N = temp;
	PWM0A_Duty(N);	//Output to Actuator
	TIMER0_ICR_R = 0x01; //Acknowldege Timber0A periodic
}
