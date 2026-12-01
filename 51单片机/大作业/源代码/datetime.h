#ifndef __DATETIME_H
#define __DATETIME_H

#include "config.h"

extern const char code WeekdayNames[7][4];

void DateTime_Init(void);
void DateTime_Update(void);
void DateTime_Set(uint16 y, uint8 m, uint8 d, uint8 h, uint8 min, uint8 s);

#endif
