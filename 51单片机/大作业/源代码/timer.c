#include "config.h"
#include "timer.h"

void Timer0_Init(void){ TMOD&=0xF0; TMOD|=0x01; TH0=0xF8; TL0=0xCD; ET0=1; TR0=1; }
void Timer1_Init(void){ TMOD&=0x0F; TMOD|=0x20; TH1=0xF6; TL1=0xF6; TR1=1; }