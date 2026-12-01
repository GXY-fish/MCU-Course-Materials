#include "config.h"
#include "datetime.h"

const char code WeekdayNames[7][4] = {"Sun","Mon","Tue","Wed","Thu","Fri","Sat"};
DateTime datetime;

void DateTime_Init(void)
{
    datetime.year = 2024;
    datetime.month = 1;
    datetime.day = 1;
    datetime.hour = 0;
    datetime.minute = 0;
    datetime.second = 0;
    datetime.weekday = 1;
}

void DateTime_Update(void)
{
    uint8 days;
    uint16 y;
    
    if(++datetime.second < 60) return;
    datetime.second = 0;
    
    if(++datetime.minute < 60) return;
    datetime.minute = 0;
    
    if(++datetime.hour < 24) return;
    datetime.hour = 0;
    
    datetime.day++;
    y = datetime.year;
    days = 31;
    
    if(datetime.month == 2) {
        days = (((y%4==0) && (y%100!=0)) || (y%400==0)) ? 29 : 28;
    } else if(datetime.month==4 || datetime.month==6 || datetime.month==9 || datetime.month==11) {
        days = 30;
    }
    
    if(datetime.day > days) {
        datetime.day = 1;
        if(++datetime.month > 12) {
            datetime.month = 1;
            datetime.year++;
        }
    }
    datetime.weekday = (datetime.weekday + 1) % 7;
}