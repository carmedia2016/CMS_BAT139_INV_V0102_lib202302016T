/*******************************************************************************
* Copyright (C) 2019 China Micro Semiconductor Limited Company. All Rights Reserved.
*
* This software is owned and published by:
* CMS LLC, No 2609-10, Taurus Plaza, TaoyuanRoad, NanshanDistrict, Shenzhen, China.
*
* BY DOWNLOADING, INSTALLING OR USING THIS SOFTWARE, YOU AGREE TO BE BOUND
* BY ALL THE TERMS AND CONDITIONS OF THIS AGREEMENT.
*
* This software contains source code for use with CMS
* components. This software is licensed by CMS to be adapted only
* for use in systems utilizing CMS components. CMS shall not be
* responsible for misuse or illegal use of this software for devices not
* supported herein. CMS is providing this software "AS IS" and will
* not be responsible for issues arising from incorrect user implementation
* of the software.
*
* This software may be replicated in part or whole for the licensed use,
* with the restriction that this Disclaimer and Copyright notice must be
* included with each copy of this software, whether used in part or whole,
* at all times.
*/



/*	Local pre-processor symbols('#define')
*****************************************************************************/

/****************************************************************************/
/*	Global variable definitions(declared in header file with 'extern')
*****************************************************************************/


/****************************************************************************/
/*	Local type definitions('typedef')
*****************************************************************************/

/****************************************************************************/
/*	Local variable  definitions('static')
*****************************************************************************/

/****************************************************************************/
/*	Local function prototypes('static')
*****************************************************************************/


/****************************************************************************/
/*	Function implementation - global ('extern') and local('static')
*****************************************************************************/

/****************************************************************************/
/*	include files
*****************************************************************************/
#include "sys_state_machine.h"
#include "user_function.h"
#include "sys_mcu_header.h"

/****************************************************************************/

/*************************************************
Description: main
Input      : 
Return     : 
Others     : 主调用函数
*************************************************/
uint8_t u8_System1msbit_cnt = 0;//1ms时钟周期在Main函数需两个周期，即u16_System1msbit_count >=1
int main(void)
{   
    //硬件配置初始化 
    Sys_HardConfigInit();
    //变量初始化
    Sys_Variableinit();

    while(1)
    {			
        //WDT_Restart();
        
        //获取状态机的状态            
        State_Context.ContextPtr( &State_Context );     

        //执行状态机对应的任务
        State_Context_Task();
               
        
        
        //用户功能任务调用（LED、KEY......）
        COM_Function();
       
        
        if(SysClockBase_ms.sys_1ms == 1)    
        {
            u8_System1msbit_cnt ++;//1ms时钟周期在Main函数存在的周期计数        
        }       
        if(u8_System1msbit_cnt>=2)
        {
            SysClockBase_ms.sys_1ms = 0;		//1ms 时钟标记清零
            u8_System1msbit_cnt =0;//1ms时钟周期在Main函数存在的周期计数值清零
        }
    }		
}



