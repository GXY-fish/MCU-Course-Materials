/*********************************************************************************************************
* Module Name: Calculator.c
* Abstract: STM32 Calculator module implementation
*********************************************************************************************************/

#include "Calculator.h"
#include "UART1.h"
#include "stm32f10x_conf.h"
#include <string.h>
#include <ctype.h>

#define CALC_END_CHAR '\r'

/* Use fputc-based output (already redirected in UART1.c via SendCharUsedByFputc) */
/* We use WriteUART1 queue method, but with manual length count (no strlen) */

static void SendString(const char *str)
{
    u8 len = 0;
    while(str[len] != 0 && len < 80) len++;
    if(len > 0) WriteUART1((u8*)str, len);
}

static void SendChar(u8 ch)
{
    WriteUART1(&ch, 1);
}

static EnumCalState s_eCalState = CAL_STATE_IDLE;
static EnumCalError s_eCalError = CAL_ERR_NONE;
static u8 s_arrExprBuf[CAL_EXPR_MAX_LEN + 1];
static u8 s_iExprLen = 0;
static float s_fResult = 0.0f;

static BOOL IsOperator(u8 ch);
static float ParseExpression(const u8 *expr, i16 *pos);
static float ParseTerm(const u8 *expr, i16 *pos);
static float ParseFactor(const u8 *expr, i16 *pos);
static float MyAtof(const u8 *str, i16 *endPos);
static void FloatToStr(float val, u8 *pBuf);

void InitCalculator(void)
{
    s_eCalState = CAL_STATE_IDLE;
    s_eCalError = CAL_ERR_NONE;
    s_iExprLen = 0;
    s_fResult = 0.0f;
    memset(s_arrExprBuf, 0, sizeof(s_arrExprBuf));

    SendString("\r\nCalculator Ready!\r\n");
    SendString("KEY1=Calc KEY2=Send KEY3=Clear\r\n");
    SendString(">");
}

void CalPoll(void)
{
    u8 arrTmp[64];
    u8 len;
    u8 i;

    while((len = ReadUART1(arrTmp, sizeof(arrTmp) - 1)) > 0)
    {
        for(i = 0; i < len; i++)
        {
            u8 ch = arrTmp[i];

            if(ch == ' ' || ch == '\t') continue;

            if(ch == CALC_END_CHAR || ch == '\n')
            {
                if(s_iExprLen > 0)
                {
                    CalCalculate();
                    SendString("\r\n>");
                }
                continue;
            }

            if(ch == 0x08 || ch == 127)
            {
                CalBackspace();
                continue;
            }

            if(s_iExprLen < CAL_EXPR_MAX_LEN - 1)
            {
                CalAddChar(ch);
            }
        }
    }
}

void CalAddChar(u8 ch)
{
    if(s_iExprLen >= CAL_EXPR_MAX_LEN - 1) return;

    s_arrExprBuf[s_iExprLen++] = ch;
    s_arrExprBuf[s_iExprLen] = 0;
    s_eCalState = CAL_STATE_IDLE;

    if(ch != '\r' && ch != '\n')
    {
        SendChar(ch);
    }
}

void CalBackspace(void)
{
    if(s_iExprLen > 0)
    {
        s_iExprLen--;
        s_arrExprBuf[s_iExprLen] = 0;
        SendChar(0x08);
        SendChar(' ');
        SendChar(0x08);
    }
}

void CalClear(void)
{
    s_iExprLen = 0;
    s_arrExprBuf[0] = 0;
    s_eCalState = CAL_STATE_IDLE;
    s_eCalError = CAL_ERR_NONE;
    s_fResult = 0.0f;
    SendString("\r\nClear!\r\n>");
}

BOOL CalIsExprReady(void)
{
    return (s_eCalState == CAL_STATE_EXPR_READY) ? TRUE : FALSE;
}

static BOOL IsOperator(u8 ch)
{
    return (ch == '+' || ch == '-' || ch == '*' || ch == '/') ? TRUE : FALSE;
}

static float MyAtof(const u8 *str, i16 *endPos)
{
    float result = 0.0f;
    float decimal = 1.0f;
    i16 i = 0;

    while(str[i] >= '0' && str[i] <= '9')
    {
        result = result * 10.0f + (float)(str[i] - '0');
        i++;
    }

    if(str[i] == '.')
    {
        i++;
        while(str[i] >= '0' && str[i] <= '9')
        {
            decimal *= 10.0f;
            result = result + (float)(str[i] - '0') / decimal;
            i++;
        }
    }

    *endPos = i;
    return result;
}

static void FloatToStr(float val, u8 *pBuf)
{
    i32 intPart;
    float fracPart;
    u8 tmpBuf[16];
    i16 len = 0;
    i16 i;

    if(val < 0)
    {
        pBuf[len++] = '-';
        val = -val;
    }

    intPart = (i32)val;
    fracPart = val - (float)intPart;

    if(intPart == 0)
    {
        pBuf[len++] = '0';
    }
    else
    {
        i16 intLen = 0;
        while(intPart > 0)
        {
            tmpBuf[intLen++] = '0' + (u8)(intPart % 10);
            intPart /= 10;
        }
        for(i = intLen - 1; i >= 0; i--)
        {
            pBuf[len++] = tmpBuf[i];
        }
    }

    if(fracPart > 0.000001f)
    {
        pBuf[len++] = '.';
        for(i = 0; i < 6; i++)
        {
            fracPart *= 10.0f;
            u8 digit = (u8)fracPart;
            pBuf[len++] = '0' + digit;
            fracPart -= (float)digit;
            if(fracPart < 0.000001f) break;
        }
        while(len > 0 && pBuf[len - 1] == '0') len--;
        if(pBuf[len - 1] == '.') len--;
    }

    pBuf[len] = 0;
}

static float ParseFactor(const u8 *expr, i16 *pos)
{
    float value = 0.0f;
    i16 i = *pos;
    i16 numEnd;

    while(expr[i] == ' ' || expr[i] == '\t') i++;

    if(expr[i] == '(')
    {
        i++;
        value = ParseExpression(expr, &i);
        while(expr[i] == ' ' || expr[i] == '\t') i++;
        if(expr[i] == ')') i++;
        else s_eCalError = CAL_ERR_BRACKET_MISMATCH;
        *pos = i;
        return value;
    }

    if(isdigit(expr[i]) || expr[i] == '.')
    {
        value = MyAtof(&expr[i], &numEnd);
        i = i + numEnd;
        *pos = i;
        return value;
    }

    s_eCalError = CAL_ERR_INVALID_EXPR;
    *pos = i;
    return 0.0f;
}

static float ParseTerm(const u8 *expr, i16 *pos)
{
    float left, right;
    i16 i = *pos;
    u8 op;

    while(expr[i] == ' ' || expr[i] == '\t') i++;
    left = ParseFactor(expr, &i);

    while(1)
    {
        while(expr[i] == ' ' || expr[i] == '\t') i++;

        if(expr[i] == '*' || expr[i] == 'x' || expr[i] == 'X' || expr[i] == '/')
        {
            op = (expr[i] == 'x' || expr[i] == 'X') ? '*' : expr[i];
            i++;
            right = ParseFactor(expr, &i);

            if(op == '*')
                left = left * right;
            else
            {
                if(right == 0.0f)
                {
                    s_eCalError = CAL_ERR_DIV_ZERO;
                    *pos = i;
                    return 0.0f;
                }
                left = left / right;
            }
        }
        else break;
    }

    *pos = i;
    return left;
}

static float ParseExpression(const u8 *expr, i16 *pos)
{
    float left, right;
    i16 i = *pos;
    u8 op;

    while(expr[i] == ' ' || expr[i] == '\t') i++;
    left = ParseTerm(expr, &i);

    while(1)
    {
        while(expr[i] == ' ' || expr[i] == '\t') i++;

        if(expr[i] == '+' || expr[i] == '-')
        {
            op = expr[i];
            i++;
            right = ParseTerm(expr, &i);

            if(op == '+')
                left = left + right;
            else
                left = left - right;
        }
        else break;
    }

    *pos = i;
    return left;
}

void CalCalculate(void)
{
    i16 pos = 0;
    u8 resultBuf[32];

    if(s_iExprLen == 0)
    {
        s_eCalError = CAL_ERR_EMPTY_EXPR;
        SendString("\r\nError: Empty!\r\n>");
        return;
    }

    s_eCalError = CAL_ERR_NONE;
    s_fResult = ParseExpression(s_arrExprBuf, &pos);

    while(s_arrExprBuf[pos] == ' ' || s_arrExprBuf[pos] == '\t') pos++;

    if(s_arrExprBuf[pos] != 0 && s_eCalError == CAL_ERR_NONE)
    {
        s_eCalError = CAL_ERR_INVALID_EXPR;
    }

    if(s_eCalError != CAL_ERR_NONE)
    {
        s_eCalState = CAL_STATE_ERROR;
        SendString("\r\nError!\r\n>");
    }
    else
    {
        s_eCalState = CAL_STATE_CALCULATED;
        FloatToStr(s_fResult, resultBuf);
        SendString("\r\n= ");
        SendString((const char*)resultBuf);
        SendString("\r\n>");
    }
}

float CalGetResult(void)
{
    return s_fResult;
}

EnumCalError CalGetError(void)
{
    return s_eCalError;
}

void CalGetResultString(u8 *pBuf)
{
    if(s_eCalError != CAL_ERR_NONE)
    {
        memcpy(pBuf, "Error", 6);
        return;
    }

    if(s_fResult == (i32)s_fResult)
    {
        i32 intVal = (i32)s_fResult;
        i16 len = 0;
        u8 tmpBuf[16];
        i16 i;

        if(intVal < 0)
        {
            pBuf[len++] = '-';
            intVal = -intVal;
        }

        if(intVal == 0)
        {
            pBuf[len++] = '0';
        }
        else
        {
            i16 intLen = 0;
            while(intVal > 0)
            {
                tmpBuf[intLen++] = '0' + (u8)(intVal % 10);
                intVal /= 10;
            }
            for(i = intLen - 1; i >= 0; i--)
            {
                pBuf[len++] = tmpBuf[i];
            }
        }
        pBuf[len] = 0;
    }
    else
    {
        FloatToStr(s_fResult, pBuf);
    }
}

u8 CalGetExprLen(void)
{
    return s_iExprLen;
}

void CalGetExprString(u8 *pBuf)
{
    memcpy(pBuf, s_arrExprBuf, s_iExprLen + 1);
}
