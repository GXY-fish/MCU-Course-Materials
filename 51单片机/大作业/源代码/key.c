#include "config.h"
#include "key.h"
#include "display.h"
#include "alarm.h"

void Key_Scan(void)
{
    if(KEY1==0){ while(KEY1==0); displayMode=!displayMode; }
    if(KEY2==0){ while(KEY2==0); alarmActive=0; alarm.triggered=0; BEEP_OFF; }
}