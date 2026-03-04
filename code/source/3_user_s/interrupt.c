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
#include "user_function.h"
#include "sys_state_machine.h"

/***************************************************************************/
void IRQ27_Handler(void) __attribute__((alias("tmm0_interrupt")));
void IRQ28_Handler(void) __attribute__((alias("tmm1_interrupt")));
void IRQ14_Handler(void) __attribute__((alias("uart1_interrupt_receive")));

/*************************************************
Description: PFC_Deal
Input      : 
Return     : 
Others     : PFC功能程序处理
*************************************************/
#define PFC_START_VALUE 1500    //设定计数值
int InducCur_Buffer[500] = {0};
int InducCur_temp,InducCur_Cnt =0;
int16_t PFC_StartCount = 0;//在工作电压范围内时延时一段后开始启用PFC函数
int16_t PFC_Init_periodDot_Val = 0;//移相点数
void PFC_Deal(void)
{
    //母线电压参考值给定处理
    PFC_VBus_RefCalc();
                     
    //电压信号滞后点数
    InducCur_Cnt++;
    if(InducCur_Cnt >= INV_Ctrl_Info.periodDot_Val)
        InducCur_Cnt = 0;
    InducCur_Buffer[InducCur_Cnt] = ADSample_Info.PFC_AC_Vol_AD_FIR;

    if(InducCur_Cnt < (INV_Ctrl_Info.periodDot_Val - PFC_Init_periodDot_Val))
        InducCur_temp = InducCur_Buffer[InducCur_Cnt + PFC_Init_periodDot_Val];
    else
        InducCur_temp = InducCur_Buffer[InducCur_Cnt-(INV_Ctrl_Info.periodDot_Val - PFC_Init_periodDot_Val)];     
    
    //InducCur_temp = ADSample_Info.PFC_AC_Vol_AD_FIR;
    
    
    /*------------------------------------------------------------------------------------*/				
    /*---------------------控制算法执行及占空比更新---------------------------------------*/	
    if( COM_RUN_STATE == State_Context.state_Value && Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE )
    {
        //更新数据值
        PFC_Ctrl_Info.AD_VBus           = ( ADSample_Info.vBus_AD_FIR * COM_VBUS_BASE) >> 10;   
        PFC_Ctrl_Info.AD_VolPeak        = ( ABSFUN(InducCur_temp))* COM_AC_VOL_BASE >> 10;   
        //PFC_Ctrl_Info.AD_VolPeak        = ( ABSFUN(ADSample_Info.PFC_AC_Vol_AD_FIR))* COM_AC_VOL_BASE >> 10;
        
        PFC_Ctrl_Info.AD_LoadCurPeak    = ((ABSFUN(ADSample_Info.curLoad_AD_FIR))* COM_CUR_LOAD_BASE >> 6)*PFC_Ctrl_Info.AC_VolBase>>9;        
        PFC_Ctrl_Info.AD_InducCurPeak   = ((ABSFUN(ADSample_Info.curInduc_AD_FIR))* COM_CUR_INDUC_BASE  >> 6)*PFC_Ctrl_Info.AC_VolBase>>9;
        
        //根据输入电压有效值变化输入基值
        PFC_Ctrl_Info.AC_VolBase = 420;//PFC_Ctrl_Info.RMS_Vol * 63 >> 7;//输入电压基值：220V*1.414 =    1.414*128 = 189.99
        if(PFC_Ctrl_Info.AC_VolBase < 250)
        {
            PFC_Ctrl_Info.AC_VolBase = 250;
        }

        //判断充电是否完成
        if( PFC_Ctrl_Info.DCDC_CHG_State == 0)              
        {
            if(PFC_StartCount <= PFC_START_VALUE)
                PFC_StartCount++;
        }
        else
        {
            PFC_StartCount = 0;//启动计数值清零 
            PFC_Ctrl_Info.PWM_Duty = 0;//占空比为零时关闭升压 
                                    
            //关闭PWM输出
            TMM->TMOER1 = _01_TMM_TMIOA0_OUTPUT_DISABLE | _02_TMM_TMIOB0_OUTPUT_DISABLE | _04_TMM_TMIOC0_OUTPUT_DISABLE | _08_TMM_TMIOD0_OUTPUT_DISABLE |
              _10_TMM_TMIOA1_OUTPUT_DISABLE | _20_TMM_TMIOB1_OUTPUT_DISABLE | _40_TMM_TMIOC1_OUTPUT_DISABLE | _80_TMM_TMIOD1_OUTPUT_DISABLE;

            PORT->P1    &= ~(1 << 3);    /* P13 output low level */ \
            PORT->P1    &= ~(1 << 5);    /* P15 output low level */ \
            PORT->P1    &= ~(1 << 2);    /* P13 output low level */ \
            PORT->P1    &= ~(1 << 4);    /* P15 output low level */ \

            //COM_PWM_Disable();	//关闭PWM输出            

            //重新进入初始化阶段
            Initial_Deal.flag.bit.Initial_Ok        = E_FALSE;
            Ready_Deal.flag.bit.Ready_Ok            = E_FALSE;
            Run_Deal.flag.bit.OpenDriver_Ok         = E_FALSE;
            
            State_Context.flag.bit.initial_Ok       = E_FALSE;            
            State_Context.flag.bit.ready_Ok         = E_FALSE;
            PFC_Ctrl_Info.vBus_Ref_SS               = PFC_VBUS_REF_INIT_SS;//电压环缓启动参考值给定              
        }
        
        
        if(PFC_StartCount >= PFC_START_VALUE)
        {
            PFC_Ctrl(); 
        }
        
                   
        //占空比更新
        if(ADSample_Info.vBus_AD_FIR < PFC_VBUS_UpLIMIT_VAL)   // 母线小于设定值时，开启PFC升压  
        {
            if(PFC_Ctrl_Info.RMS_InductorCur > 200)//带载时限制占空比
            {
                if(PFC_Ctrl_Info.PWM_Duty > (PFC_Ctrl_Info.PWM_Period-16))
                {
                    PFC_Ctrl_Info.PWM_Duty = (PFC_Ctrl_Info.PWM_Period-16);
                }
            }
            
            if(PFC_Ctrl_Info.PWM_Duty < 0)
                TMM->TMGRC1 = 0; //PWM2的输出占空比设置   TMGRC1寄存器为TMGRA1寄存器的缓冲寄存器                        
            else
                TMM->TMGRC1 = PFC_Ctrl_Info.PWM_Duty ; //PWM2的输出占空比设置   TMGRC1寄存器为TMGRA1寄存器的缓冲寄存器                        
        }
        else    // 母线大于设定母线电压时，直接关闭驱动 
        {
            TMM->TMGRC1 = 0; //占空比为零时关闭升压 
            
            //当母线电压大于设定值时，将积分累积误差缩小到设定值，加快响应
            if(PFC_PID_Vol.err_Integral > 0)
            {
                PFC_PID_Vol.err_Integral = PFC_PID_Vol.err_Integral>>1;//积分累计值初始化 
            }                
        }
    }
}

/*************************************************
Description: INV_Deal
Input      : 
Return     : 
Others     : INV功能程序处理
*************************************************/
void INV_Deal(void)
{
    //更新数据值    
    INV_Ctrl_Info.AC_Vol_Peak       = - ADSample_Info.INV_AC_Vol_AD_FIR * 2 ;	
    INV_Ctrl_Info.curLoad_Peak      =   ADSample_Info.curLoad_AD_FIR * 2;
    INV_Ctrl_Info.curInduc_Peak     = - ADSample_Info.curInduc_AD_FIR * 2;	        
    
    /*------------------------------------------------------------------------------------*/				
    /*---------------------控制算法执行及占空比更新---------------------------------------*/	
    if( COM_RUN_STATE == State_Context.state_Value && Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE )
    {            
        if(COM_Ctr_Info.PWM_Enable == 0)
        {        
            //打开INV状态时PWM口
            TMM->TMOER1 = _01_TMM_TMIOA0_OUTPUT_DISABLE | _00_TMM_TMIOB0_OUTPUT_ENABLE | _04_TMM_TMIOC0_OUTPUT_DISABLE | _00_TMM_TMIOD0_OUTPUT_ENABLE |
                          _00_TMM_TMIOA1_OUTPUT_ENABLE | _20_TMM_TMIOB1_OUTPUT_DISABLE | _00_TMM_TMIOC1_OUTPUT_ENABLE | _80_TMM_TMIOD1_OUTPUT_DISABLE;	
            INV_Ctrl_Info.periodDot_Cnt = 0;
            COM_Ctr_Info.PWM_Enable = 1;
        }
              
        
        /*------------------------------------------------------------------------------------*/				
        /*---------------------启机时屏蔽短路信号50ms或电压大于100V启用短路保护---------------*/			    
         if(INV_Ctrl_Info.AC_Vol_RMS > INV_ACOUT_SCP_START_VAL || \
            INV_Ctrl_Info.short_Start_Cnt >= INV_Ctrl_Info.short_Start_Time_Val) //输出电压大于100V << 2 或者启机时输出电压一直低于5V超过50ms  清标志启用短路保护
         {
             INV_Ctrl_Info.short_Start_Flag = 0;   //0:启用短路功能             
         }
     
        //"INV_Ctrl_Info.short_start_Flag==1"时未启用短路保护时，在运行态判断电压是否在短路状态计数
        if( INV_Ctrl_Info.short_Start_Flag == 1&&\
            ADSample_Info.INV_AC_Vol_AD_FIR > -INV_Ctrl_Info.V_ACOUT_P_SCP_Val &&\
            ADSample_Info.INV_AC_Vol_AD_FIR <  INV_Ctrl_Info.V_ACOUT_P_SCP_Val && \
            (ADSample_Info.curInduc_AD_FIR > (INV_Ctrl_Info.I_ACOUT_P_SCP_Val>>1)    ||\
             ADSample_Info.curInduc_AD_FIR <(-INV_Ctrl_Info.I_ACOUT_P_SCP_Val>>1)) )    //启机短路检测判断
        {
           INV_Ctrl_Info.short_Vol_Peak_Cnt ++;
        }
        else
        {
            INV_Ctrl_Info.short_Vol_Peak_Cnt = 0;
        }
                 
        //逆变控制
        INV_Ctrl();

        //接入市电锁相处理
        INV_Lock_Phase();        

        //限制工作周期
        if(INV_Ctrl_Info.PWM_Period < 3205) INV_Ctrl_Info.PWM_Period = 3232;//52Hz
        if(INV_Ctrl_Info.PWM_Period > 3472) INV_Ctrl_Info.PWM_Period = 3432;//48Hz
        
        //占空比、周期更新
        TMM->TMGRA0 = INV_Ctrl_Info.PWM_Period;	//Set pwm period
        
        TMM->TMGRD0 = 1;//PWM2的输出占空比设置   TMGRC1寄存器为TMGRA1寄存器的缓冲寄存器         
        TMM->TMGRC1 = INV_Ctrl_Info.PWM_Duty; //PWM2的输出占空比设置   TMGRC1寄存器为TMGRA1寄存器的缓冲寄存器          
        
    }
    

}
/*************************************************
Description: tmm0_interrupt(上溢周期点产生中断)
Input      : 
Return     : 
Others     : 输出电压：      200倍,有偏置电压2.5V;   
             电感/负载电流： 10倍,有偏置电压2.5V;    
             母线电压：      166.6倍;   
             工作电源：      6倍;
*************************************************/
//#pragma arm section code = "RAMCODE"
void tmm0_interrupt(void)
{
    //LED_GREEN_OFF;
    uint8_t tmsr0_temp,tmier0_temp;
    /*------------------------------------------------------------------------------------*/
    /*---------------------PWM寄存器值暂存------------------------------------------------*/	
    tmsr0_temp = TMM->TMSR0;
    tmier0_temp = TMM->TMIER0;

    /*------------------------------------------------------------------------------------*/
    /*---------------------清除TMM0中断挂起-----------------------------------------------*/		 
    INTC_ClearPendingIRQ(TMM0_IRQn); /* clear INTTMM0 interrupt flag */	
    TMM->TMIER0 = 0x00U;

    if(COM_Ctr_Info.INV_PFC_Mode_Select == INV_MODE)//INV模式：放电
    {
        //过零点切换控制
        INV_Zero_Switch();
    }
    else if(COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE)//PFC模式：充电
    {
        //过零点切换控制
        PFC_ZeroSwitch_Ctrl();  
    }       
        
    //error关闭驱动           
    COM_CloseDrive();      

    //输入频率检测  
    PFC_AC_Vol_FreCalc();
    
    //输出频率检测  
    INV_AC_Vol_FreCalc();

	
   

    /*------------------------------------------------------------------------------------*/
    /*---------------------AD采样及数据处理-----------------------------------------------*/	
    COM_VolSample(); //电压采样延后，影响输入电流THD     //输出电压采样获取处理 

    COM_Altern_Sample();					//辅助电源、温度、VREF采样值获取         		        				   
    COM_CurSample();               		    //逆变电流采样获取处理  

    //母线过压或者逆变故障时给升压侧发送故障信号
     if(ADSample_Info.vBus_AD_FIR >= COM_VBUS_OVP2_VAL ||System_ProtectFlag_Info.all!=0)
     {
        VBUS_OVER_ENABLE;
        if(System_ProtectFlag_Info.all == 0)
        {
            System_ProtectFlag_Info.all |= E_VBUS_OVP;
        }
     }
     
    /*------------------------------------------------------------------------------------*/		
    /*-------------------------功率、有效值计算-------------------------------------------*/     
    if( COM_RUN_STATE == State_Context.state_Value && Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE )
    {   
        RMS_PQ_Info.INV_AC_Vol_Peak     = ADSample_Info.INV_AC_Vol_AD_FIR;
    }
    else
    {
        RMS_PQ_Info.out_RMS_INV_AC_Vol      = 0;
        RMS_PQ_Info.out_RMS_INV_AC_Vol_Hold = 0;
        RMS_PQ_Info.sum_INV_AC_Vol          = 0;
        INV_Ctrl_Info.AC_Vol_RMS            = 0;
        RMS_PQ_Info.INV_AC_Vol_Peak         = 0;  
    }
    RMS_PQ_Info.PFC_AC_Vol_Peak     = ADSample_Info.PFC_AC_Vol_AD_FIR;     
    RMS_PQ_Info.curLoad_Peak        = ADSample_Info.curLoad_AD_FIR;   
    RMS_PQ_Info.curInduc_Peak       = ADSample_Info.curInduc_AD_FIR;  
    RMS_PQ_Info.periodDot_Val       = COM_RMS_DOT_VAL;
    RMS_PQ_Info.dot_Reciprocal      = COM_RMS_DOT_RECIPROCAL;
    
    RMS_PQ_Calc(&RMS_PQ_Info);

    INV_Ctrl_Info.vBus              =   ADSample_Info.vBus_AD_FIR;
    if(COM_Ctr_Info.INV_PFC_Mode_Select == INV_MODE)//INV模式：放电
    {
        INV_Deal();
    }
    else if(COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE)//PFC模式：充电
    {
        PFC_Deal();    
    } 
    
    //市电是否OK逻辑处理
    COM_UPS_Deal();
        
    /*------------------------------------------------------------------------------------*/			
    /*------------------------正弦查表计数值更新----------------------------------------*/
    INV_Ctrl_Info.periodDot_Cnt++;
    if( INV_Ctrl_Info.periodDot_Cnt >= INV_Ctrl_Info.periodDot_Val )
    {
        INV_Ctrl_Info.periodDot_Cnt     = 0;	
    }	

    /*------------------------------------------------------------------------------------*/			
    /*------------------------UART0串口调试-----------------------------------------------*/		
    User_UART_View();
    SysClockBase_ms.sys_PWM_Base = 1;
    
    //LED_GREEN_ON;
    /*------------------------------------------------------------------------------------*/		
    /*------------------------清除对应标志位与使能中断------------------------------------*/			
    TMM->TMSR0 = tmsr0_temp & (uint8_t)~_01_TMM0_INTA_GENERATE_FLAG;//清除与TMGRA0匹配产生的中断标志位
    TMM->TMSR0 = 0;//清除标志位
    TMM->TMIER0 = tmier0_temp;

}
//#pragma arm section

/*************************************************
Description: tmm1_interrupt(下溢零点产生中断)
Input      : 
Return     : 
Others     : 
*************************************************/
void tmm1_interrupt(void)  
{
    uint8_t  tmsr1_temp,tmier1_temp;
    /*------------------------------------------------------------------------------------*/
    /*---------------------PWM寄存器值暂存------------------------------------------------*/	
    tmsr1_temp = TMM->TMSR1;
    tmier1_temp = TMM->TMIER1;


    /*-------------------------清除对应标志位与使能中断-----------------------------------*/			
    TMM->TMSR1 = tmsr1_temp & (uint8_t)~_01_TMM1_INTA_GENERATE_FLAG;//清除与TMGRA0匹配产生的中断标志位
    TMM->TMSR1 = 0;//清除标志位
    TMM->TMIER1 = tmier1_temp;
    
}

/*************************************************
Description: uart1_interrupt_receive
Input      : 
Return     : 
Others     : uart1接收中断：DCDC侧数据接收
*************************************************/
void uart1_interrupt_receive(void)
{
    volatile uint8_t rx_data;
    volatile uint8_t err_type;
		
    INTC_ClearPendingIRQ(SR1_IRQn);//清接收中断标志位
    err_type    = (uint8_t)(SCI0->SSR03 & 0x0007U);
    SCI0->SIR03 = (uint16_t)err_type;
				
    rx_data     = SCI0->RXD1;

    /*------------------------------------------------------------------------------------*/	
    /*------------------------将数据存入receiveArray数组----------------------------------*/	  
    if ( 0 == UART1_Info.RXD_Flag )
    {	
     //-----------------------------------------------------------
     if (( 0 == UART1_Info.RXD_Len ) && ( 0xAA != rx_data ))
       {
            UART1_Info.RXD_Len = 0;
            UART1_Info.RXD_B[0] = 0;
            UART1_Info.RXD_Flag = 0;
       }	
//       else if (( 1 == UART1_Info.recv_Len ) && ( 0x55 != rx_data ))
//      {
//            UART1_Info.recv_Len = 0;
//            UART1_Info.receiveArray[1] = 0;
//            UART1_Info.recv_Flag = 0;
//       }
       else
       {
            //-----------------------------------------------------------
            UART1_Info.RXD_B[UART1_Info.RXD_Len ++] = rx_data;

           if ( UART1_Info.RXD_Len >= UART1_RECE_NUM )	 
                UART1_Info.RXD_Flag = 1;     
       }				
    } 
        
}

/*************************************************
Description: SysTick_Handler
Input      : 
Return     : 
Others     : 系统定时器中断服务函数
*************************************************/
void SysTick_Handler(void)
{
    SysClockBase_ms.sys_1ms = 1;  
    SysClockBase_ms.LED_1ms = 1;	     
    SysClockBase_ms.faultCheck_1ms = 1;	    //故障检测1ms 时钟标记     
    SysClockBase_ms.readyCheck_1ms = 1;	    //故障检测1ms 时钟标记     
    SysClockBase_ms.sys_Mode_1ms = 1;

    UART1_Info.TXD_Period_Cnt++;

    //DCDC侧传输故障逻辑处理
    if( UARTx_DC_Info.err_Code != 0 && \
        System_ProtectFlag_Info.all == 0  &&\
        INV_Ctrl_Info.mode_Operate == NORMAL_MODE)
    {          
        System_ProtectFlag_Info.all |= E_DCDC_ERR;
    }  

   //前级充电是否完成
   if( UARTx_DC_Info.CHG_FinishState == 1)//终止充电判断
   {           
        PFC_Ctrl_Info.DCDC_CHG_State = 1;   
   }
   else if( UARTx_DC_Info.CHG_FinishState == 0)//需要充电判断
   {         
        PFC_Ctrl_Info.DCDC_CHG_State = 0;
   }    
    
    
    //运行态判断如果一直没有输出启用短路
    if(COM_Ctr_Info.INV_PFC_Mode_Select == INV_MODE)//INV模式：放电
    {
        if( (COM_RUN_STATE == State_Context.state_Value && \
            Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE   &&\
            INV_Ctrl_Info.short_Start_Cnt <= INV_Ctrl_Info.short_Start_Time_Val)) //进入运行态设定时间强制开启
        {
            INV_Ctrl_Info.short_Start_Cnt ++;
        }
    }
}

/*************************************************
Description: HardFault_Handler
Input      : 
Return     : 
Others     : 硬故障中断服务函数
*************************************************/
void HardFault_Handler(void)
{
    //关闭PWM
    INV_RY1_DISABLE;
    PFC_RY2_DISABLE;
    COM_PWM_Disable();	//关闭PWM输出 
    State_Context.state_Value = COM_FAULT_STATE;
}
