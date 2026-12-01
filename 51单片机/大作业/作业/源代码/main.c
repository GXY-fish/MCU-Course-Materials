#include "config.h"
#include "datetime.h"
#include "display.h"
#include "key.h"
#include "led.h"
#include "alarm.h"
#include "eeprom.h"
#include "timer.h"
#include "uart.h"

bit timeChanged=0;

void main(void)
{
    DateTime_Init(); LED_Init(); Display_Init(); Timer1_Init(); UART_Init(); EEPROM_Load(); Timer0_Init(); EA=1;
    UART_SendCode("\r\n=== 51 Clock ===\r\n");
    while(1){ Key_Scan(); UART_ProcessCommand(); }
}

void Timer0_ISR() interrupt 1
{
    static uint16 cnt=0;
    TH0=0xF8; TL0=0xCD;
    Display_Scan();
    if(++cnt>=500){ cnt=0; DateTime_Update(); timeChanged=1; UART_PrintDateTime(); Alarm_Check(); LED_Flow(); }
}