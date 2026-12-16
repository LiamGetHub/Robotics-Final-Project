#include "Keypad.h"

#define RELEASE_SAMPLES 5     
#define SAMPLE_MS       10

uint32_t KeyColumn(char k){
    switch(k){
        case '1': case '4': case '7': case '*': return 0x04;  // PA2
        case '2': case '5': case '8': case '0': return 0x08;  // PA3
        case '3': case '6': case '9': case '#': return 0x10;  // PA4
        default:                                return 0x20;  // PA5 (A-D)
    }
}

uint32_t ReadRows(uint32_t col){
    uint32_t rows;
    int32_t s = StartCritical();         
    GPIO_PORTA_DATA_R = col;
    (void)GPIO_PORTD_DATA_R;             
    rows = GPIO_PORTD_DATA_R & 0x0F;
    EndCritical(s);
    return rows;
}

void WaitForRelease(char k){
    uint32_t col = KeyColumn(k);
    uint32_t quiet = 0;
    while(quiet < RELEASE_SAMPLES){
        Delay1ms(SAMPLE_MS);
        if(ReadRows(col) == 0){
            quiet++;                     
        } else {
            quiet = 0;                  
        }
    }
}
