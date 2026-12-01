#include "config.h"
#include "alarm.h"

Alarm alarm={7,0,0,0};
bit alarmActive=0;

void Alarm_Check(void)
{
    if(alarm.enabled&&!alarm.triggered&&datetime.hour==alarm.hour&&datetime.minute==alarm.minute&&datetime.second==0){ alarm.triggered=1; alarmActive=1; }
    if(alarmActive) BEEP_ON; else BEEP_OFF;
    if(datetime.hour==0&&datetime.minute==0&&datetime.second==0) alarm.triggered=0;
}