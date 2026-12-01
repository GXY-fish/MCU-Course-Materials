#include "config.h"
#include "led.h"

static uint8 pos=0;

void LED_Init(void){ LED1=1; LED2=1; LED3=1; LED4=1; pos=0; }

void LED_Flow(void){ LED1=1; LED2=1; LED3=1; LED4=1; switch(pos){ case 0: LED1=0; break; case 1: LED2=0; break; case 2: LED3=0; break; case 3: LED4=0; break; } pos=(pos+1)&3; }