/*********************************************************************************************************
* Module Name: Main.c
* Abstract: Main program - hardware init and main loop
* Version: 1.0.0
* Note: Need to enable Options for Target -> Code Generation -> Use MicroLIB
*********************************************************************************************************/

#include "Main.h"
#include "stm32f10x_conf.h"
#include "DataType.h"
#include "NVIC.h"
#include "SysTick.h"
#include "RCC.h"
#include "Timer.h"
#include "UART1.h"
#include "LED.h"
#include "KeyOne.h"
#include "ProcKeyOne.h"
#include "Calculator.h"

/*********************************************************************************************************
* Internal function declarations
*********************************************************************************************************/
static void InitSoftware(void);
static void InitHardware(void);
static void Proc2msTask(void);
static void Proc1SecTask(void);

/*********************************************************************************************************
* InitSoftware - Initialize software modules
*********************************************************************************************************/
static void InitSoftware(void)
{
    InitCalculator();
}

/*********************************************************************************************************
* InitHardware - Initialize hardware modules (must init UART first)
*********************************************************************************************************/
static void InitHardware(void)
{  
    SystemInit();
    InitRCC();
    InitNVIC();
    InitUART1(115200);
    InitTimer();
    InitLED();
    InitSysTick();
    InitKeyOne();
    InitProcKeyOne();
}

/*********************************************************************************************************
* Proc2msTask - 2ms task
* - LED flicker
* - Key scan every 10ms
* - UART poll for calculator input
*********************************************************************************************************/
static void Proc2msTask(void)
{
    static i16 s_iCnt5 = 0;
    
    if(Get2msFlag())
    { 
        LEDFlicker(250);
        
        if(s_iCnt5 >= 4)
        { 
            ScanKeyOne(KEY_NAME_KEY1, ProcKeyUpKey1, ProcKeyDownKey1);
            ScanKeyOne(KEY_NAME_KEY2, ProcKeyUpKey2, ProcKeyDownKey2);
            ScanKeyOne(KEY_NAME_KEY3, ProcKeyUpKey3, ProcKeyDownKey3);
            
            s_iCnt5 = 0;
        }
        else
        {
            s_iCnt5++;
        }     
        
        CalPoll();
        
        Clr2msFlag();
    }
}

/*********************************************************************************************************
* Proc1SecTask - 1 second task
*********************************************************************************************************/
static void Proc1SecTask(void)
{ 
    if(Get1SecFlag())
    {
        Clr1SecFlag();
    }    
}

/*********************************************************************************************************
* main
*********************************************************************************************************/
int main(void)
{ 
    InitHardware();
    InitSoftware();
    
    while(1)
    {
        Proc2msTask();
        Proc1SecTask();   
    }
}
