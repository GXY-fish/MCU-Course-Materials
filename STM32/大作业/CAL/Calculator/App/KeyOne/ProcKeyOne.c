/*********************************************************************************************************
* Module Name: ProcKeyOne.c
* Abstract: Key processing - calculator functions
*********************************************************************************************************/

#include "ProcKeyOne.h"
#include "UART1.h"
#include "Calculator.h"
#include <string.h>

static void SendString(const char *str)
{
    u8 len = 0;
    while(str[len] != 0 && len < 80) len++;
    if(len > 0) WriteUART1((u8*)str, len);
}

void InitProcKeyOne(void)
{
}

void ProcKeyDownKey1(void)
{
}

void ProcKeyUpKey1(void)
{
    if(CalGetExprLen() == 0)
    {
        SendString("\r\n(empty)\r\n>");
        return;
    }
    CalCalculate();
}

void ProcKeyDownKey2(void)
{
}

void ProcKeyUpKey2(void)
{
    u8 arrResult[32];

    if(CalGetExprLen() == 0)
    {
        SendString("\r\nPlease input expression!\r\n>");
        return;
    }

    CalGetResultString(arrResult);
    SendString("\r\nResult: ");
    SendString((char*)arrResult);
    SendString("\r\n>");
}

void ProcKeyDownKey3(void)
{
}

void ProcKeyUpKey3(void)
{
    CalClear();
}