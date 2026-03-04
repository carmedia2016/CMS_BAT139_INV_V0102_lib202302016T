/*****************************************************************************
Copyright (C) 2021 China Micro Semiconductor Limited Company. All Rights Reserved.
@Description: 
@Author     : 
@Version    : 0.0.1  
@History    : 
@Attention  ：
*****************************************************************************/

#ifndef __INV_CTRL_H
#define __INV_CTRL_H

#include "stdint.h"

#define     SPWMDUTY_DN_LIMIT                           (8*1)
#define     SPWMDUTY_UP_LIMIT                           (INV_PWM_PERIOD-SPWMDUTY_DN_LIMIT) //限制占空比
  
#define     INV_CUR_UP_LIMIT                            (21000)
#define     INV_CUR_DN_LIMIT                            (-21000)

//----------------------------------------------------------------------------------------------
typedef struct
{
        int16_t     test_Cnt;
        int8_t      SDS_Flag;//降压启动标记 
        int32_t     SDS_AMP_REF_Val;//输出降压电压幅值系数设定    
        int32_t     SDS_I_ACOUT_P_Val;//降压启动电流触发阈值
    
        int32_t     DCIM_Val;    
        int32_t     DCIM_Val_Fir;
        int32_t     DCIM_Sum;
    
        int32_t     vBus;
        int32_t     PWM_Freq_Init_TempFir;
        int32_t     PWM_Freq_Init_Temp;
        int32_t     PWM_Freq_Init;
        int32_t     PWM_Period_Init;
        int32_t     PWM_Period;
        int32_t     PWM_Duty;
        int32_t     PWM_DutyA;
        int32_t     PWM_DutyB;    
        int32_t     PWM_Duty_Up;
        int32_t     PWM_Duty_Dn;    
        int32_t     AC_Vol_RMS; 
        int32_t     AC_Vol_Peak;
        int16_t     AC_Vol_Freq;
        int32_t     AC_Vol_AMP_Target_Ref;//软启动参考值
        int32_t     AC_Vol_AMP_Target;//幅值
        int16_t     SS_Step_Value;        
        int8_t      SS_Shift_Value;       
        int32_t     SS_AMP_Target_Hold;             
        int32_t     curLoad_RMS;
        int32_t     curLoad_Peak; 
        int32_t     curInduc_Peak;
        int16_t     I_ACOUT_P_SCP_Val;
        int16_t     V_ACOUT_P_SCP_Val;
        
        int32_t     curInduc_RMS;
        uint8_t     short_Start_Flag;//0：表示短路功能启用  ;1：表示短路功能关闭
        int16_t     short_Start_Cnt; //启用短路计数值
        int16_t     short_Start_Time_Val; //设定计数次数，大于此计数值强制开启短路功能
        int16_t     short_Vol_Peak_Cnt; //用于启机短路判断计数
        int16_t     short_Vol_Peak_Time_Val; //用于启机短路判断计数阈值
        int32_t     active_Power;//有功功率    
        int32_t     apparent_Power;//视在功率
        int32_t     reavtive_Power;//无功功率  
        uint16_t    periodDot_Cnt;
        uint32_t    periodDot_Val;  
        uint16_t    periodDot_Val_Half;          
        int32_t     virtual_Res_Coeff;//虚拟阻抗系数
        int32_t     virtual_Res_Coeff_Min;//虚拟阻抗系数最小值
        int8_t      mode_Operate;//开环or闭环
        int8_t      mode_PID_Loop;//PID环路模式：单环or双环
        int8_t      mode_Repeat_Ctrl;//重复控制使能
        int8_t      mode_Power_Ctrl;//限功率控制使能 
        int8_t      mode_PQ_Droop_Ctrl;//PQ下垂控制使能 
        int8_t      mode_AC_Freq_Select;//50Hz/60Hz
        int8_t      mode_AC_Software_Ctrl;//AC输出软启动控制
       
        int16_t     curLoop_Up;
        int16_t     curLoop_Dn;								 
const short int     *SineTab_Ptr;
           void     (*Calc)();          /* Pointer to calculation function */
}INV_Ctrl_Var_t;
void INV_Ctrl(void); 
extern INV_Ctrl_Var_t INV_Ctrl_Info;



typedef struct
{
    
        uint8_t     switch_Mode;//过零切换模式：0-正常过零切换模式，1-短路过零切换模式    
        uint8_t     reverse_Flag;//0，1两个状态，状态改变即开始反相,过零点换向标志
        int16_t     pos_Neg_Flag;//当前管子状态：正向或反向，正负半周标志
        int16_t     short_Pos_Reverse_Val;//短路时，正过零反相计数值给定
        int16_t     short_Neg_Reverse_Val;//短路时，负过零反相计数值给定	
    
        int16_t     short_Start_Cnt;

}INV_Zero_Switch_Var_t;


void INV_Lock_Phase(void);
void INV_Zero_Switch(void); 
extern INV_Zero_Switch_Var_t  INV_Zero_Switch_Info;


#endif
/*-------------------------------------------------------------------------------------
*  No more.
*------------------------------------------------------------------------------------*/
