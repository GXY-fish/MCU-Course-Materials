#include "config.h"
#include "display.h"
#include "datetime.h"

uint8 displayMode = 0;

/* 段码表 0-9 */
static const uint8 code seg[] = {0x03, 0x9F, 0x25, 0x0D, 0x99, 0x49, 0x41, 0x1F, 0x01, 0x09};

void Display_Init(void)
{
    SegmentG1 = 1;
    SegmentG2 = 1;
    SegmentG3 = 1;
    SegmentG4 = 1;
    P0 = 0xFF;
}

void Display_Scan(void)
{
    static uint8 p = 0;
    uint8 a, b, c, d;
    
    if(displayMode == 0) {
        a = datetime.hour / 10;
        b = datetime.hour % 10;
        c = datetime.minute / 10;
        d = datetime.minute % 10;
    } else {
        a = datetime.month / 10;
        b = datetime.month % 10;
        c = datetime.day / 10;
        d = datetime.day % 10;
    }
    
    /* 先关闭所有位选 */
    SegmentG1 = 1;
    SegmentG2 = 1;
    SegmentG3 = 1;
    SegmentG4 = 1;
    
    /* 显示当前位 */
    switch(p) {
        case 0: P0 = seg[a]; SegmentG1 = 0; break;
        case 1: P0 = seg[b]; SegmentG2 = 0; break;
        case 2: P0 = seg[c]; SegmentG3 = 0; break;
        case 3: P0 = seg[d]; SegmentG4 = 0; break;
    }
    
    p = (p + 1) & 0x03;
}