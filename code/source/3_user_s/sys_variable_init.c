/*****************************************************************************
Copyright (C) 2021 China Micro Semiconductor Limited Company. All Rights Reserved.
@Description: 
@Author     : 
@Version    : 0.0.1  
@History    : 
@Attention  ：
*****************************************************************************/

/****************************************************************************/
/*----include files---------------------------------------------------------*/
#include "sys_mcu_header.h"
#include "sys_define_param.h"
/***************************************************************************/

extern const short int Sine_Table_50Hz[];
extern const short int Sine_Table_60Hz[];
/*************************************************
Description: Sys_Variableinit
Input      : 
Return     : 
Others     : 
*************************************************/

void Sys_Variableinit(void)
{    
    
    UART1_Info.RXD_CRC_Init = 0xffff;//初始化CRC寄存器初始值
    UART1_Info.TXD_CRC_Init = 0xffff;//初始化CRC寄存器初始值
    COM_Ctr_Info.PWM_Enable             = 0;//开驱动使能信号    
    COM_Ctr_Info.PFC_AC_Vol_OK_Cnt      = 0;
    COM_Ctr_Info.PFC_AC_Vol_OK_TimeVal  = 1300;//检测市电OK
    
    COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt     = 0;
    COM_Ctr_Info.PFC_AC_Vol_NOK_TimeVal = 25;//检测市电NOK

    COM_Ctr_Info.NO_Mode_OK_Cnt         = 0; 
    COM_Ctr_Info.NO_Mode_OK_TimeVal     = 40; 
    
    COM_Ctr_Info.PFC_FREQ_Cnt           =0;
    COM_Ctr_Info.PFC_FREQ_TimeVal       = 1500;
    COM_Ctr_Info.PFC_FREQ_State         = 0;//频率检测OK状态为 1
    
    COM_Ctr_Info.INV_PFC_Mode_Select    = 0;//默认INV模式

    INV_Ctrl_Info.DCIM_Sum      = 0;
    INV_Ctrl_Info.DCIM_Val_Fir  = 0;         
    INV_PID_DCIM.out            = 0;    
    INV_PID_DCIM.err_Integral   = 0;   
    INV_Ctrl_Info.PWM_Freq_Init = INV_PWM_FREQ;
    INV_Ctrl_Info.I_ACOUT_P_SCP_Val = INV_I_ACOUT_P_SCP_VAL;
    INV_Ctrl_Info.V_ACOUT_P_SCP_Val = INV_V_ACOUT_P_SCP_VAL;
    
    INV_Ctrl_Info.SDS_AMP_REF_Val   = INV_SDS_AMP_REF_VAL;
    INV_Ctrl_Info.SDS_I_ACOUT_P_Val = INV_SDS_I_ACOUT_P_VAL;//降压启动电流触发阈值
    
    UPS_Ctr_Info.PWM_Period     = 0;//UPS计算更新的周期
    UPS_Ctr_Info.delta_CMP_Val  = 0;//输出电压与输入电压过零点的CMP点数计数差值
    UPS_Ctr_Info.delta_P        = 0;//输出与输入过零点的差值*50
    UPS_Ctr_Info.delta_T        = 0;//

    UPS_Ctr_Info.lock_Phase_Cnt = 0;
    UPS_Ctr_Info.lock_Phase_Val = 190;//工频周期
    
    UPS_Ctr_Info.lock_Phase_OK      = 0;//锁相OK
    UPS_Ctr_Info.lock_Phase_OK_Cnt  = 0;//锁相OK计数
    UPS_Ctr_Info.V_ACIN_OK          = 0;//市电接入OK标志
    UPS_Ctr_Info.V_ACIN_OK_Cnt      = 0;//市电接入OK计数 
    
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_P   = 0;//正半周市电接入NOK计数  
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_N   = 0;//负半周市电接入NOK计数
    
    UPS_Ctr_Info.V_ACIN_HYS_ADV     = 0;//1：市电波形滞后；2：市电波形超前
    UPS_Ctr_Info.PFC_CMP_Val        = 0;//保存输入电压掉电时的CMP点数计数
    
    UPS_Ctr_Info.flag1  = 0; 
    UPS_Ctr_Info.flag2  = 0; 
    UPS_Ctr_Info.flag3  = 0;   


    //--------------------------------------------------------------------------------------
    #if INV_AC_VOL_FREQ_SELECT == INV_AC_VOL_FREQ_50HZ
        INV_Ctrl_Info.SineTab_Ptr           = &Sine_Table_50Hz[0];
        INV_Ctrl_Info.periodDot_Val         = SPWMWAVE_DOT_50Hz;
        INV_Ctrl_Info.periodDot_Val_Half    = SPWMWAVE_DOT_50Hz_2;
    
        INV_Repeat_Info.periodDot_Val           = SPWMWAVE_DOT_50Hz;     
        INV_Ctrl_Info.short_Vol_Peak_Time_Val   = SPWMWAVE_DOT_50Hz_4;//检测半周期
    
        RMS_PQ_Info.dot_Reciprocal              = SPWMWAVE_DOT_RECIPROCAL_50Hz; 
    
    #else
        INV_Ctrl_Info.SineTab_Ptr           = &Sine_Table_60Hz[0];
        INV_Ctrl_Info.periodDot_Val         = SPWMWAVE_DOT_60Hz;
        INV_Ctrl_Info.periodDot_Val_Half    = SPWMWAVE_DOT_60Hz_2;
    
        INV_Repeat_Info.periodDot_Val           = SPWMWAVE_DOT_60Hz;     
        INV_Ctrl_Info.short_Vol_Peak_Time_Val   = SPWMWAVE_DOT_60Hz_4;//检测半周期

        RMS_PQ_Info.dot_Reciprocal              = SPWMWAVE_DOT_RECIPROCAL_60Hz;

    
    #endif


    //--------------------------------------------------------------------------------------
    #if ( OPERATING_MODE == NORMAL_MODE )			 		
        INV_Ctrl_Info.AC_Vol_AMP_Target_Ref     = INV_AC_VOL_AMP_VAL_NORMAL_REF;
    #else
        INV_Ctrl_Info.AC_Vol_AMP_Target_Ref     = INV_AC_VOL_AMP_VAL_DEBUG_REF; 
    #endif	

    
    INV_Parall_Info.Flag.masterFlag         = 0;		//默认非主机，检测后确认本机状态  
    INV_Parall_Info.Flag.slaveFlag          = 0;		//默认非从机，检测后确认本机状态      
    INV_Parall_Info.Flag.syn_Freq_OK        = 0;       
    INV_Parall_Info.Flag.selectStateOK      = 0;
    INV_Parall_Info.slave_Cnt               = 0;
    INV_Parall_Info.master_Cnt              = 0;
    INV_Parall_Info.selectSlave_Cnt         = 0;    
    INV_Parall_Info.judge_Vol_RMS_Val       = INV_JUDGE_VOL_RMS_VAL;
    

    
    RMS_PQ_Info.out_RMS_INV_AC_Vol          = 0;  
    RMS_PQ_Info.out_RMS_PFC_AC_Vol          = 0;      
    RMS_PQ_Info.out_RMS_CurInduc            = 0;
    RMS_PQ_Info.out_RMS_CurLoad             = 0;    
    RMS_PQ_Info.out_P                       = 0;
    RMS_PQ_Info.periodDot_Cnt               = 0;    
    INV_PID_Power.ref                       = INV_POWER_REF;//功率环参考值初始化

    //准备态相关标记清零
    AD_Correct_V_ACOUT.Flag.bit.ADRef_Correct_Ok    = E_FALSE;
    AD_Correct_V_ACIN.Flag.bit.ADRef_Correct_Ok     = E_FALSE;
    AD_Correct_I_Induc.Flag.bit.ADRef_Correct_Ok    = E_FALSE;
    AD_Correct_I_Load.Flag.bit.ADRef_Correct_Ok     = E_FALSE;
    AD_Correct_Vref.Flag.bit.ADRef_Correct_Ok       = E_FALSE;
    
    AD_Correct_V_ACOUT.Flag.all             = 0;
    AD_Correct_V_ACIN.Flag.all              = 0;
    AD_Correct_I_Induc.Flag.all             = 0;
    AD_Correct_I_Load.Flag.all              = 0;    
    AD_Correct_Vref.Flag.all                = 0;
    
    StartCheck_Flag_Info.all                = 0;
    System_ProtectFlag_Info.all             = 0;
    
    
    INV_Ctrl_Info.short_Start_Time_Val      = INV_ACOUT_SCP_START_TIME;//(ms)
    INV_Ctrl_Info.short_Start_Flag          = INV_ACOUT_SCP_START_FLAG;//初始态不启用短路功能
    INV_Ctrl_Info.PWM_Period_Init           = INV_PWM_PERIOD;
    INV_Ctrl_Info.PWM_Period                = INV_PWM_PERIOD;
    INV_Ctrl_Info.mode_Operate              = OPERATING_MODE;
    INV_Ctrl_Info.mode_PID_Loop             = INV_DOUBLE_LOOP;
    INV_Ctrl_Info.mode_Repeat_Ctrl          = INV_REPEAT_CTRL_SELECT;//重复控制使能
    INV_Ctrl_Info.mode_Power_Ctrl           = INV_POWER_CTRL_SELECT;//限功率控制使能 
    INV_Ctrl_Info.mode_PQ_Droop_Ctrl        = INV_PQ_DROOP_CTRL_SELECT;//PQ下垂控制使能     
    INV_Ctrl_Info.mode_AC_Freq_Select       = INV_AC_VOL_FREQ_SELECT;//50Hz/60Hz 
    INV_Ctrl_Info.mode_AC_Software_Ctrl     = INV_SOFTWARE_CTRL_SELECT;//AC输出软启动控制
   
    INV_Ctrl_Info.virtual_Res_Coeff         = INV_VIRTUAL_RES;//虚拟阻抗  
    INV_Ctrl_Info.virtual_Res_Coeff_Min         = INV_VIRTUAL_RES_MIN;//虚拟阻抗 
    
    INV_Ctrl_Info.curLoop_Up                = INV_CUR_UP_LIMIT;
    INV_Ctrl_Info.curLoop_Dn                = INV_CUR_DN_LIMIT;  
    INV_Ctrl_Info.PWM_Duty_Up               = SPWMDUTY_UP_LIMIT;
    INV_Ctrl_Info.PWM_Duty_Dn               = SPWMDUTY_DN_LIMIT;      
    INV_Ctrl_Info.short_Vol_Peak_Cnt        = 0;
    INV_Ctrl_Info.SS_Step_Value             = INV_SOFTWARE_STEP_VALUE;//AC缓启动时，幅值系数每次步进值        
    INV_Ctrl_Info.SS_Shift_Value            = INV_SOFTWARE_SHIFT_VALUE;//AC缓启动时，幅值系数缩放移位值       
    INV_Ctrl_Info.SS_AMP_Target_Hold        = INV_SOFTWARE_HOLD_INIT;//放大后的幅值系数初始值 

    INV_Ctrl_Info.short_Start_Cnt           = 0;
    INV_Zero_Switch_Info.switch_Mode        = 0;

    
    PFC_Ctrl_Info.AC_VolBase        = 255;//输入电压基准初始值
    PFC_Ctrl_Info.PWM_Period        = PFC_PWM_PERIOD;
    PFC_Ctrl_Info.PWM_Duty          = 0;//占空比为零时关闭升压        
    PFC_Ctrl_Info.vBus_Ref_SS       = PFC_VBUS_REF_INIT_SS;//电压环缓启动参考值给定  
    PFC_Ctrl_Info.PWM_Duty_Up       = PFC_PWM_DUTY_UP_LIMIT;
    PFC_Ctrl_Info.PWM_Duty_Dn       = PFC_PWM_DUTY_DN_LIMIT;
    PFC_PID_Vol.err_Integral        = 0;//积分累计值初始化
    PFC_PID_Cur.err_Integral        = 0;//积分累计值初始化
    PFC_Ctrl_Info.PFC_FreqOK_Cnt    = 0;    

    StartCheck_Flag_Info.bit.auxPower_High_OK   = E_FALSE;
    StartCheck_Flag_Info.bit.auxPower_Low_OK    = E_FALSE;
    StartCheck_Flag_Info.bit.AC_Vol_High_OK     = E_FALSE;
    StartCheck_Flag_Info.bit.AC_Vol_Low_OK      = E_FALSE; 
    StartCheck_Flag_Info.bit.FREQ_High_OK       = E_FALSE;
    StartCheck_Flag_Info.bit.FREQ_Low_OK        = E_FALSE;     
    StartCheck_Flag_Info.bit.vBus_High_OK       = E_FALSE;
    StartCheck_Flag_Info.bit.vBus_Low_OK        = E_FALSE;      
    
    COM_StartCheck_AuxPower_Up.period_Cnt       = 0;
    COM_StartCheck_AuxPower_Down.period_Cnt     = 0;
    PFC_StartCheck_AC_VOL_Up.period_Cnt         = 0;
    PFC_StartCheck_AC_VOL_Down.period_Cnt       = 0;
    
    COM_Ctr_Info.operate_Mode                   =    OPERATING_MODE;

}


/*************************************************
Description: PFC_Variableinit
Input      : 
Return     : 
Others     : 从待机状态切换工作态变量初始化
*************************************************/
extern int16_t Short_Count,Short_Count1;
extern int16_t	RepeatOut[480] ;
extern int16_t	RepeatErr[480] ;
extern int16_t  INV_AC_Vol_table[680];
extern int16_t PFC_AC_Vol_table[680];
int16_t i = 0;
void PFC_Run_VariableInit(void)
{     
    COM_Ctr_Info.PWM_Enable         = 0;//开驱动使能信号    
    UPS_Ctr_Info.PWM_Period         = 0;//UPS计算更新的周期
    UPS_Ctr_Info.delta_CMP_Val      = 0;//输出电压与输入电压过零点的CMP点数计数差值
    UPS_Ctr_Info.delta_P            = 0;//输出与输入过零点的差值*50
    UPS_Ctr_Info.delta_T            = 0;//
    
    UPS_Ctr_Info.lock_Phase_Cnt     = 0;
    
    UPS_Ctr_Info.lock_Phase_OK      = 0;//锁相OK
    UPS_Ctr_Info.lock_Phase_OK_Cnt  = 0;//锁相OK计数
    UPS_Ctr_Info.V_ACIN_OK          = 0;//市电接入OK标志
    UPS_Ctr_Info.V_ACIN_OK_Cnt      = 0;//市电接入OK计数 
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_P   = 0;//正半周市电接入NOK计数  
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_N   = 0;//负半周市电接入NOK计数      
    UPS_Ctr_Info.V_ACIN_HYS_ADV     = 0;//1：市电波形滞后；2：市电波形超前
    UPS_Ctr_Info.PFC_CMP_Val        = 0;//保存输入电压掉电时的CMP点数计数
    
    UPS_Ctr_Info.flag1  = 0; 
    UPS_Ctr_Info.flag2  = 0; 
    UPS_Ctr_Info.flag3  = 0;     


    
    INV_Ctrl_Info.AC_Vol_AMP_Target     = 0;
    PFC_Ctrl_Info.DCDC_CHG_Out          = 0;
    
    PFC_Ctrl_Info.AC_VolBase            = 255;//输入电压基准初始值
    PFC_Ctrl_Info.PWM_Period            = PFC_PWM_PERIOD;
    PFC_Ctrl_Info.PWM_Duty              = 0;//占空比为零时关闭升压        
    PFC_Ctrl_Info.vBus_Ref_SS           = PFC_VBUS_REF_INIT_SS;//电压环缓启动参考值给定  
    PFC_Ctrl_Info.PWM_Duty_Up           = PFC_PWM_DUTY_UP_LIMIT;
    PFC_Ctrl_Info.PWM_Duty_Dn           = PFC_PWM_DUTY_DN_LIMIT;
    PFC_PID_Vol.err_Integral            = 0;//积分累计值初始化
    PFC_PID_Cur.err_Integral            = 0;//积分累计值初始化
    PFC_Ctrl_Info.Zero_DutySS           = PFC_Ctrl_Info.PWM_Period*9 >> 7;//PFC过零缓占空比启动
    PFC_Ctrl_Info.PFC_FreqOK_Cnt        = 0;
    
    //准备态相关标记清零
    StartCheck_Flag_Info.bit.AC_Vol_High_OK             = E_FALSE;
    StartCheck_Flag_Info.bit.AC_Vol_Low_OK              = E_FALSE; 
    StartCheck_Flag_Info.bit.FREQ_High_OK               = E_FALSE;
    StartCheck_Flag_Info.bit.FREQ_Low_OK                = E_FALSE;     
    StartCheck_Flag_Info.bit.vBus_High_OK               = E_FALSE;
    StartCheck_Flag_Info.bit.vBus_Low_OK                = E_FALSE;    
    
    COM_StartCheck_AuxPower_Up.period_Cnt               = 0;
    COM_StartCheck_AuxPower_Down.period_Cnt             = 0;
    PFC_StartCheck_AC_VOL_Up.period_Cnt                 = 0;
    PFC_StartCheck_AC_VOL_Down.period_Cnt               = 0;

    //减少市电转逆变切换时间，因此放在PFC初始化中
    for(i= 0;i<680;i++)
    {
        if(i<480)
        {
            RepeatOut[i] = 0;
            RepeatErr[i] = 0;
        }
        INV_AC_Vol_table[i] = 0;
    }
    
    RMS_PQ_Info.out_RMS_INV_AC_Vol          = 0; 
    RMS_PQ_Info.sum_INV_AC_Vol              = 0;
    //短路相关变量初始化
    Short_Count     = 0;
    Short_Count1    = 0;
    INV_Ctrl_Info.short_Vol_Peak_Cnt        = 0;
    INV_Ctrl_Info.short_Start_Cnt           = 0;
    INV_Zero_Switch_Info.switch_Mode        = 0;
    INV_Ctrl_Info.short_Start_Flag          = INV_ACOUT_SCP_START_FLAG;//初始态不启用短路功能    
}


/*************************************************
Description: INV_Variableinit
Input      : 
Return     : 
Others     : 从待机状态切换工作态变量初始化
*************************************************/
void INV_Run_VariableInit(void)
{  
    COM_Ctr_Info.PWM_Enable = 0;//开驱动使能信号
    INV_Ctrl_Info.test_Cnt = 0;
    
   
    //减少市电转逆变切换时间，因此放在PFC初始化中
    for(i= 0;i<680;i++)
    {
        if(i<480)
        {
            RepeatOut[i] = 0;
            RepeatErr[i] = 0;
        }
        INV_AC_Vol_table[i] = 0;
        PFC_AC_Vol_table[i] = 0;
    }    
    RMS_PQ_Info.out_RMS_INV_AC_Vol          = 0; 
    RMS_PQ_Info.out_RMS_INV_AC_Vol_Hold     = 0;
    RMS_PQ_Info.sum_INV_AC_Vol              = 0;
    RMS_PQ_Info.sum_INV_AC_Vol_Hold         = 0;
    RMS_PQ_Info.out_RMS_PFC_AC_Vol          = 0; 
    RMS_PQ_Info.out_RMS_PFC_AC_Vol_Hold     = 0;
    RMS_PQ_Info.sum_PFC_AC_Vol              = 0;
    RMS_PQ_Info.sum_PFC_AC_Vol_Hold         = 0; 
    
 
    
    UPS_Ctr_Info.PWM_Period         = 0;//UPS计算更新的周期
    UPS_Ctr_Info.delta_CMP_Val      = 0;//输出电压与输入电压过零点的CMP点数计数差值
    UPS_Ctr_Info.delta_P            = 0;//输出与输入过零点的差值*50
    UPS_Ctr_Info.delta_T            = 0;//

    UPS_Ctr_Info.lock_Phase_Cnt     = 0;
    
    UPS_Ctr_Info.lock_Phase_OK      = 0;//锁相OK
    UPS_Ctr_Info.lock_Phase_OK_Cnt  = 0;//锁相OK计数
    UPS_Ctr_Info.V_ACIN_OK          = 0;//市电接入OK标志
    UPS_Ctr_Info.V_ACIN_OK_Cnt      = 0;//市电接入OK计数 
    
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_P   = 0;//正半周市电接入NOK计数  
    UPS_Ctr_Info.V_ACIN_NOK_Cnt_N   = 0;//负半周市电接入NOK计数
    
    UPS_Ctr_Info.V_ACIN_HYS_ADV     = 0;//1：市电波形滞后；2：市电波形超前
    UPS_Ctr_Info.PFC_CMP_Val        = 0;//保存输入电压掉电时的CMP点数计数
    
    UPS_Ctr_Info.flag1              = 0; 
    UPS_Ctr_Info.flag2              = 0; 
    UPS_Ctr_Info.flag3              = 0;   

    INV_Repeat_Info.err             = 0; 
    INV_Repeat_Info.out             = 0;    
    INV_PID_Vol.out                 = 0;
    INV_PID_Cur.out                 = 0;    
    INV_PID_Vol.err_Integral        = 0;
    INV_PID_Cur.err_Integral        = 0;

    INV_Ctrl_Info.DCIM_Sum      = 0;
    INV_Ctrl_Info.DCIM_Val_Fir  = 0;         
    INV_PID_DCIM.out            = 0;    
    INV_PID_DCIM.err_Integral   = 0;  
    
    
    INV_Ctrl_Info.AC_Vol_AMP_Target = 0;
    PFC_Ctrl_Info.DCDC_CHG_Out      = 0;
    
    #if INV_AC_VOL_FREQ_SELECT == INV_AC_VOL_FREQ_50HZ
        INV_Ctrl_Info.SineTab_Ptr           = &Sine_Table_50Hz[0];
        INV_Ctrl_Info.periodDot_Val         = SPWMWAVE_DOT_50Hz;
        INV_Ctrl_Info.periodDot_Val_Half    = SPWMWAVE_DOT_50Hz_2;
    
        INV_Repeat_Info.periodDot_Val           = SPWMWAVE_DOT_50Hz;     
        INV_Ctrl_Info.short_Vol_Peak_Time_Val   = SPWMWAVE_DOT_50Hz_4;//检测半周期
    
        RMS_PQ_Info.dot_Reciprocal              = SPWMWAVE_DOT_RECIPROCAL_50Hz;
 
    
    #else
        INV_Ctrl_Info.SineTab_Ptr           = &Sine_Table_60Hz[0];
        INV_Ctrl_Info.periodDot_Val         = SPWMWAVE_DOT_60Hz;
        INV_Ctrl_Info.periodDot_Val_Half    = SPWMWAVE_DOT_60Hz_2;
    
        INV_Repeat_Info.periodDot_Val           = SPWMWAVE_DOT_60Hz;     
        INV_Ctrl_Info.short_Vol_Peak_Time_Val   = SPWMWAVE_DOT_60Hz_4;//检测半周期

        RMS_PQ_Info.dot_Reciprocal              = SPWMWAVE_DOT_RECIPROCAL_60Hz;
        RMS_PQ_Info.periodDot_Val               = SPWMWAVE_DOT_60Hz;    
    
    #endif


    //--------------------------------------------------------------------------------------
    #if ( OPERATING_MODE == NORMAL_MODE )			 		
        INV_Ctrl_Info.AC_Vol_AMP_Target_Ref     = INV_AC_VOL_AMP_VAL_NORMAL_REF;
    #else
        INV_Ctrl_Info.AC_Vol_AMP_Target_Ref     = INV_AC_VOL_AMP_VAL_DEBUG_REF; 
    #endif	

    
    INV_Parall_Info.Flag.masterFlag         = 0;		//默认非主机，检测后确认本机状态  
    INV_Parall_Info.Flag.slaveFlag          = 0;		//默认非从机，检测后确认本机状态      
    INV_Parall_Info.Flag.syn_Freq_OK        = 0;       
    INV_Parall_Info.Flag.selectStateOK      = 0;
    INV_Parall_Info.slave_Cnt               = 0;
    INV_Parall_Info.master_Cnt              = 0;
    INV_Parall_Info.selectSlave_Cnt         = 0;    
    INV_Parall_Info.judge_Vol_RMS_Val       = INV_JUDGE_VOL_RMS_VAL;
    
    
    RMS_PQ_Info.out_RMS_INV_AC_Vol          = 0;  
    RMS_PQ_Info.out_RMS_PFC_AC_Vol          = 0;      
    RMS_PQ_Info.out_RMS_CurInduc            = 0;
    RMS_PQ_Info.out_RMS_CurLoad             = 0;    
    RMS_PQ_Info.out_P                       = 0;
    RMS_PQ_Info.periodDot_Cnt               = 0;    
    INV_PID_Power.ref                       = INV_POWER_REF;//功率环参考值初始化
 
    
    INV_Ctrl_Info.short_Start_Time_Val      = INV_ACOUT_SCP_START_TIME;//(ms)
    INV_Ctrl_Info.short_Start_Flag          = INV_ACOUT_SCP_START_FLAG;//初始态不启用短路功能
    INV_Ctrl_Info.PWM_Freq_Init             = INV_PWM_FREQ;
    INV_Ctrl_Info.PWM_Period_Init           = INV_PWM_PERIOD;
    INV_Ctrl_Info.PWM_Period                = INV_PWM_PERIOD;
    INV_Ctrl_Info.mode_Operate              = OPERATING_MODE;
    INV_Ctrl_Info.mode_PID_Loop             = INV_DOUBLE_LOOP;
    INV_Ctrl_Info.mode_Repeat_Ctrl          = INV_REPEAT_CTRL_SELECT;//重复控制使能
    INV_Ctrl_Info.mode_Power_Ctrl           = INV_POWER_CTRL_SELECT;//限功率控制使能 
    INV_Ctrl_Info.mode_PQ_Droop_Ctrl        = INV_PQ_DROOP_CTRL_SELECT;//PQ下垂控制使能     
    INV_Ctrl_Info.mode_AC_Freq_Select       = INV_AC_VOL_FREQ_SELECT;//50Hz/60Hz 
    INV_Ctrl_Info.mode_AC_Software_Ctrl     = INV_SOFTWARE_CTRL_SELECT;//AC输出软启动控制
   
    INV_Ctrl_Info.virtual_Res_Coeff         = INV_VIRTUAL_RES;//虚拟阻抗  
    INV_Ctrl_Info.virtual_Res_Coeff_Min     = INV_VIRTUAL_RES_MIN;//虚拟阻抗 
    
    INV_Ctrl_Info.curLoop_Up                = INV_CUR_UP_LIMIT;
    INV_Ctrl_Info.curLoop_Dn                = INV_CUR_DN_LIMIT;  
    INV_Ctrl_Info.PWM_Duty_Up               = SPWMDUTY_UP_LIMIT;
    INV_Ctrl_Info.PWM_Duty_Dn               = SPWMDUTY_DN_LIMIT;      

    
    INV_Ctrl_Info.SS_Step_Value             = INV_SOFTWARE_STEP_VALUE;//AC缓启动时，幅值系数每次步进值        
    INV_Ctrl_Info.SS_Shift_Value            = INV_SOFTWARE_SHIFT_VALUE;//AC缓启动时，幅值系数缩放移位值       
    INV_Ctrl_Info.SS_AMP_Target_Hold        = INV_SOFTWARE_HOLD_INIT;//放大后的幅值系数初始值 

    INV_Ctrl_Info.short_Vol_Peak_Cnt        = 0;
    INV_Ctrl_Info.short_Start_Cnt           = 0;
    INV_Zero_Switch_Info.switch_Mode        = 0;

    //准备态相关标记清零
    StartCheck_Flag_Info.bit.AC_Vol_High_OK = E_FALSE;
    StartCheck_Flag_Info.bit.AC_Vol_Low_OK  = E_FALSE; 
    StartCheck_Flag_Info.bit.FREQ_High_OK   = E_FALSE;
    StartCheck_Flag_Info.bit.FREQ_Low_OK    = E_FALSE;     
    StartCheck_Flag_Info.bit.vBus_High_OK   = E_FALSE;
    StartCheck_Flag_Info.bit.vBus_Low_OK    = E_FALSE;  
    
}



/*-------------------------------------------------------------------------------------
 *  No more.
 *------------------------------------------------------------------------------------*/


