#ifndef _CALCULATOR_H_
#define _CALCULATOR_H_

/*********************************************************************************************************
* 模块名称：Calculator.h
* 摘    要：STM32嵌入式计算器模块头文件
* 当前版本：1.0.0
* 编    写：AI Assistant
* 完成日期：2025年
* 功    能：支持加减乘除、多个运算符、括号、多位数和浮点数的计算器
*********************************************************************************************************/

#include "DataType.h"

// 计算器状态枚举
typedef enum
{
    CAL_STATE_IDLE = 0,       // 空闲状态，等待输入
    CAL_STATE_EXPR_READY,    // 表达式已就绪，可以计算
    CAL_STATE_CALCULATED,    // 计算完成
    CAL_STATE_ERROR          // 计算错误
} EnumCalState;

// 计算器错误类型
typedef enum
{
    CAL_ERR_NONE = 0,         // 无错误
    CAL_ERR_DIV_ZERO,         // 除零错误
    CAL_ERR_INVALID_EXPR,     // 无效表达式
    CAL_ERR_BRACKET_MISMATCH, // 括号不匹配
    CAL_ERR_EMPTY_EXPR        // 空表达式
} EnumCalError;

// 表达式缓冲区最大长度
#define CAL_EXPR_MAX_LEN  64
#define CAL_RESULT_MAX_LEN 32

// API函数声明
void  InitCalculator(void);                          // 初始化计算器
void  CalAddChar(u8 ch);                             // 添加一个字符到表达式
void  CalBackspace(void);                             // 删除表达式最后一个字符
void  CalClear(void);                                 // 清除表达式
BOOL  CalIsExprReady(void);                           // 表达式是否已就绪
void  CalCalculate(void);                             // 执行计算
float CalGetResult(void);                             // 获取计算结果
EnumCalError CalGetError(void);                       // 获取错误类型
void  CalGetResultString(u8 *pBuf);                   // 获取结果字符串
u8    CalGetExprLen(void);                            // 获取当前表达式长度
void  CalGetExprString(u8 *pBuf);                     // 获取表达式字符串
void  CalPoll(void);                                  // 轮询处理（处理UART接收）

#endif /* _CALCULATOR_H_ */
