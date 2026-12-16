
#include "LCD.h"

void IntToStr(uint32_t n, char *buf){
	char tmp[11];
	int i = 0, j = 0;
	do {
		tmp[i++] = '0' + (n % 10);
		n /= 10;
	}while(n > 0);
	while(i > 0){
		buf[j++] = tmp[--i];
	}
	buf[j] = '\0';
}



