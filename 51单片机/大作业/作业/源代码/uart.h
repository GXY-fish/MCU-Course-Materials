#ifndef __UART_H
#define __UART_H

#include "config.h"

void UART_Init(void);
void UART_SendByte(uint8 dat);
void UART_SendString(char *s);
void UART_SendCode(const char code *s);
void UART_PrintDateTime(void);
void UART_ProcessCommand(void);

#endif