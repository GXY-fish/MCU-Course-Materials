#include "config.h"
#include "datetime.h"
#include <string.h>

#define RX_BUF_SIZE 32
static char xdata rxBuf[RX_BUF_SIZE];
static uint8 rxIdx = 0;
static bit rxRdy = 0;
static char xdata txBuf[30];

void UART_Init(void)
{
    SCON = 0x50;
    PCON = 0x80;
    ES = 1;
    EA = 1;
}

void UART_SendByte(uint8 d)
{
    SBUF = d;
    while(!TI);
    TI = 0;
}

void UART_SendString(char *s)
{
    while(*s) UART_SendByte(*s++);
}

void UART_SendCode(const char code *s)
{
    while(*s) UART_SendByte(*s++);
}

void UART_PrintDateTime(void)
{
    uint16 y;
    uint8 m, d, h, mi, s, w;
    
    y = datetime.year;
    m = datetime.month;
    d = datetime.day;
    h = datetime.hour;
    mi = datetime.minute;
    s = datetime.second;
    w = datetime.weekday;
    
    txBuf[0] = '0' + y / 1000;
    txBuf[1] = '0' + (y / 100) % 10;
    txBuf[2] = '0' + (y / 10) % 10;
    txBuf[3] = '0' + y % 10;
    txBuf[4] = '-';
    txBuf[5] = '0' + m / 10;
    txBuf[6] = '0' + m % 10;
    txBuf[7] = '-';
    txBuf[8] = '0' + d / 10;
    txBuf[9] = '0' + d % 10;
    txBuf[10] = ' ';
    txBuf[11] = '0' + h / 10;
    txBuf[12] = '0' + h % 10;
    txBuf[13] = ':';
    txBuf[14] = '0' + mi / 10;
    txBuf[15] = '0' + mi % 10;
    txBuf[16] = ':';
    txBuf[17] = '0' + s / 10;
    txBuf[18] = '0' + s % 10;
    txBuf[19] = ' ';
    txBuf[20] = WeekdayNames[w][0];
    txBuf[21] = WeekdayNames[w][1];
    txBuf[22] = WeekdayNames[w][2];
    txBuf[23] = '\r';
    txBuf[24] = '\n';
    txBuf[25] = 0;
    
    UART_SendString(txBuf);
}

static void ParseCmd(void)
{
    uint16 y;
    uint8 m, d, h, mi, s;
    
    /* SET 2026-04-02 22:55:00 */
    if(rxBuf[0]=='S' && rxBuf[1]=='E' && rxBuf[2]=='T' && rxBuf[3]==' ') {
        y = (rxBuf[4]-'0')*1000 + (rxBuf[5]-'0')*100 + (rxBuf[6]-'0')*10 + (rxBuf[7]-'0');
        m = (rxBuf[9]-'0')*10 + (rxBuf[10]-'0');
        d = (rxBuf[12]-'0')*10 + (rxBuf[13]-'0');
        h = (rxBuf[15]-'0')*10 + (rxBuf[16]-'0');
        mi = (rxBuf[18]-'0')*10 + (rxBuf[19]-'0');
        s = (rxBuf[21]-'0')*10 + (rxBuf[22]-'0');
        
        if(y>=2000 && y<=2099 && m>=1 && m<=12 && d>=1 && d<=31 && h<=23 && mi<=59 && s<=59) {
            datetime.year = y;
            datetime.month = m;
            datetime.day = d;
            datetime.hour = h;
            datetime.minute = mi;
            datetime.second = s;
            UART_SendCode("OK\r\n");
            return;
        }
        UART_SendCode("ERR\r\n");
        return;
    }
    
    /* ALM OFF / ALM 07:30 */
    if(rxBuf[0]=='A' && rxBuf[1]=='L' && rxBuf[2]=='M' && rxBuf[3]==' ') {
        if(rxBuf[4]=='O' && rxBuf[5]=='F' && rxBuf[6]=='F') {
            alarm.enabled = 0;
            alarmActive = 0;
            BEEP_OFF;
            UART_SendCode("OK\r\n");
            return;
        }
        h = (rxBuf[4]-'0')*10 + (rxBuf[5]-'0');
        mi = (rxBuf[7]-'0')*10 + (rxBuf[8]-'0');
        if(h<=23 && mi<=59) {
            alarm.hour = h;
            alarm.minute = mi;
            alarm.enabled = 1;
            alarm.triggered = 0;
            UART_SendCode("OK\r\n");
            return;
        }
        UART_SendCode("ERR\r\n");
        return;
    }
}

void UART_ProcessCommand(void)
{
    uint8 i;
    if(!rxRdy) return;
    ParseCmd();
    rxRdy = 0;
    rxIdx = 0;
    for(i = 0; i < RX_BUF_SIZE; i++) rxBuf[i] = 0;
}

void UART_ISR() interrupt 4
{
    if(RI) {
        RI = 0;
        if(SBUF=='\r' || SBUF=='\n') {
            if(rxIdx > 0) {
                rxBuf[rxIdx] = 0;
                rxRdy = 1;
            }
        } else if(rxIdx < RX_BUF_SIZE - 1) {
            rxBuf[rxIdx++] = SBUF;
        }
    }
}