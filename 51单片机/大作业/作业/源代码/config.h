#ifndef __CONFIG_H
#define __CONFIG_H

#include <reg52.h>
#include <intrins.h>

/*========== 硬件引脚定义 (根据例程) ==========*/
// 数码管段码 - P0口
// 数码管位选 - P2.3~P2.0 (与例程一致)
sbit SegmentG1 = P2^3;   // 数码管第1位
sbit SegmentG2 = P2^2;   // 数码管第2位  
sbit SegmentG3 = P2^1;   // 数码管第3位
sbit SegmentG4 = P2^0;   // 数码管第4位

// LED - P2.4~P2.7 (低电平点亮，与例程一致)
sbit LED1 = P2^4;
sbit LED2 = P2^5;
sbit LED3 = P2^6;
sbit LED4 = P2^7;

// 按键 - P3.2~P3.4 (低电平有效)
sbit KEY1 = P3^2;
sbit KEY2 = P3^3;
sbit KEY3 = P3^4;

// 蜂鸣器 - P1.0 (低电平响)
sbit BEEP = P1^0;

/*========== 常用宏定义 ==========*/
#define BEEP_ON  (BEEP = 0)
#define BEEP_OFF (BEEP = 1)

#define LED_ON   (LED1 = 0; LED2 = 0; LED3 = 0; LED4 = 0)
#define LED_OFF  (LED1 = 1; LED2 = 1; LED3 = 1; LED4 = 1)

/*========== 数据类型 ==========*/
typedef unsigned char  uint8;
typedef unsigned int   uint16;

/*========== 时间结构体 ==========*/
typedef struct {
    uint16 year;
    uint8  month;
    uint8  day;
    uint8  hour;
    uint8  minute;
    uint8  second;
    uint8  weekday;  // 0=Sun, 1=Mon, ...
} DateTime;

/*========== 闹钟结构体 ==========*/
typedef struct {
    uint8 hour;
    uint8 minute;
    uint8 enabled;
    uint8 triggered;
} Alarm;

/*========== 全局变量声明 ==========*/
extern DateTime datetime;
extern Alarm    alarm;
extern uint8    displayMode;
extern bit      timeChanged;
extern bit      alarmActive;

#endif