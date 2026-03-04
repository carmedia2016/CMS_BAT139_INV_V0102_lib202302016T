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
#include "sys_state_machine.h"
#include "sys_mcu_header.h"
/***************************************************************************/

/*************************************************
Description: User_DelayTime_ms
Input      : 
Return     : 
Others     : ms延时函数
*************************************************/
void User_DelayTime_ms(uint32_t delay)
{
	uint32_t i,j;
	
	for(i=0; i<delay; i++)
	{
		for(j=0; j<10000; j++) //1ms,64M
		{
			;
		}
	}
}


/*************************************************
Description: User_DelayTime_us
Input      : 
Return     : 
Others     : us延时函数
*************************************************/
void User_DelayTime_us(uint32_t delay)
{
	uint32_t i,j;
	
	for(i=0; i<delay; i++)
	{
		for(j=0; j<12; j++) //1ms,64M
		{
			;
		}
	}
}


/*************************************************
Description: User_LED_Deal
Input      : 
Return     : 
Others     : LED指示灯逻辑
*************************************************/
void User_LED_ms(LED_Ctr_Var_t *LED_Info)
{
    if ( 1 == LED_Info->flag_1ms )   
    {
        LED_Info->period_Cnt ++;
    }
    
    if(LED_Info->cycle_Cnt <LED_Info->cycle_Val || LED_Info->cycle_Val==0)
    {
        if( LED_Info->period_Cnt < LED_Info->on_Val )   
        {
            LED_GREEN_ON;
        }
        else if( LED_Info->period_Cnt < LED_Info->period_Val)   
        {
            LED_GREEN_OFF;
        }
        else                                  
        {
            LED_Info->period_Cnt = 0;	
            if(LED_Info->cycle_Val>0)
            {
                LED_Info->cycle_Cnt ++;
            }
        }	
    }   
    else if(LED_Info->cycle_Cnt >=LED_Info->cycle_Val)
    {
        if( LED_Info->period_Cnt < (LED_Info->period_Val<<2))   
        {
            LED_GREEN_OFF;
        }
        else                                  
        {
            LED_Info->period_Cnt = 0;	
            LED_Info->cycle_Cnt = 0;
        }	      
    }
}

/*************************************************
Description: User_LED_Deal
Input      : 
Return     : 
Others     : LED指示灯逻辑
*************************************************/
void User_LED_Deal(void)
{
    LED_Ctr_Info.flag_1ms = SysClockBase_ms.LED_1ms;
    
/*---------------------------初始准备状态绿灯闪烁-------------------------------------------*/
	if ( System_ProtectFlag_Info.all == 0 &&
	     State_Context.state_Value <= COM_READY_STATE )
    {
        LED_Ctr_Info.on_Val = 250;
        LED_Ctr_Info.period_Val = 1500; 
        User_LED_ms(&LED_Ctr_Info);	         

    }
/*----------------------------运行状态绿灯常亮---------------------------------------------*/
    else if ( COM_RUN_STATE == State_Context.state_Value )
    {
        LED_Ctr_Info.on_Val =1000;
        LED_Ctr_Info.period_Val = 1500;        
        User_LED_ms(&LED_Ctr_Info);       
    }             
/*-------------------------------故障状态绿灯灭 1HZ-------------------------------------*/
    else 
    {
        LED_Ctr_Info.on_Val =200;
        LED_Ctr_Info.period_Val = 400;
        switch( System_ProtectFlag_Info.all )
        {               
            case 1:  //过载  LED闪烁2次  
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 2;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 2:  //母线过欠压  LED闪烁3次                  
            case 4:  
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 3;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 8:  //输出电压过欠压  LED闪烁4次                  
            case 16:  
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 4;
                User_LED_ms(&LED_Ctr_Info);
                break;  
            case 32:  //输出电压短路  LED闪烁5次                  
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 5;
                User_LED_ms(&LED_Ctr_Info);
                break;                  
            case 64:  //辅助电源过欠压  LED闪烁6次                  
            case 128:  
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 6;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 256:  //过温  LED闪烁7次
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 7;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 512:  //
            case 1024:  //过流  LED闪烁8次                
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 8;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 2048:  //初始化失败  LED闪烁9次              
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 9;
                User_LED_ms(&LED_Ctr_Info);
                break;
            case 4096:  //DCDC侧故障  LED闪烁10次
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 10;
                User_LED_ms(&LED_Ctr_Info);
                break;                 
            case 8192:  //通信故障  LED闪烁11次
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 11;
                User_LED_ms(&LED_Ctr_Info);
                break;  
            case 16384:  //VREF异常  LED闪烁12次
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 12;
                User_LED_ms(&LED_Ctr_Info);
                break;                
            default: //  绿灯闪13次
                if(LED_Ctr_Info.cycle_Cnt == 0)
                    LED_Ctr_Info.cycle_Val = 13;
                User_LED_ms(&LED_Ctr_Info);
                break;
        } 	
    }
    SysClockBase_ms.LED_1ms = 0;
    LED_Ctr_Info.flag_1ms = 0;
}


/*************************************************
Description: Key_Calc
Input      : 
Return     : 
Others     : 按键功能程序逻辑处理
*************************************************/
void Key_Calc( Key_Var_t *key )
{
    /*------------------------------------------------------------------------------------*/
    if( key->in == key->ref_Active_Level )	//输入电平与设定有效电平一致
    {
        if ( key->release_Cnt > 0 )                   
        {
            key->release_Cnt--;			  
        }
        if ( key->close_Cnt < key->c_Delay_Val )  //按键闭合计数比较
        {
            key->close_Cnt++;
        }
        else
        {
              key->close_Cnt = 0;
              key->out_State = E_KEY_CLOSE;  //表示按键按下
        }
    }
    else  //输入电平与设定有效电平不一致
    {
        if ( key->close_Cnt > 0 )                    
        {
            key->close_Cnt--;			
        }
        if ( key->release_Cnt < key->r_Delay_Val )  //按键松开计数比较
        {
            key->release_Cnt++;
        }
        else
        {
              key->release_Cnt = 0;
              key->out_State = E_KEY_RELEASE;   //表示按键松开 
        }
    }
}


/*************************************************
Description: User_Key_Deal
Input      : 
Return     : 
Others     : 按键状态处理
*************************************************/
uint8_t u8_Key_SW_InvOn_Flag = 0;
uint16_t u16_InvOn_Start_count = 0; 
uint16_t u16_INV_RY1OFF_Count = 0; 
void User_Key_Deal(void)
{
  	if (SysClockBase_ms.sys_1ms == 1 )
    {  							
        //开关机按钮	
        Key_SW_InvOn.in = INV_ON_SWITCH;
        Key_SW_InvOn.Calc( &Key_SW_InvOn );

        if(u16_InvOn_Start_count <= COM_INV_ON_DELAY_TIME) 
        {
            u16_InvOn_Start_count++;
        }
        
        if(u16_InvOn_Start_count >= COM_INV_ON_DELAY_TIME) //开机延时时间
        {       
            //逆变按钮信号逻辑处理					
            if ( Key_SW_InvOn.out_State == E_KEY_CLOSE  && COM_Ctr_Info.INV_Enable_Flag == 0 && u8_Key_SW_InvOn_Flag == 0 )	
            {               
                u8_Key_SW_InvOn_Flag = 1; //“0”表示按键松开，“1”表示按键未松开            
                COM_Ctr_Info.INV_Enable_Flag = 1;//开逆变器
            }
            else  if( Key_SW_InvOn.out_State == E_KEY_CLOSE && COM_Ctr_Info.INV_Enable_Flag == 1 && u8_Key_SW_InvOn_Flag == 0)  	                                  		
            {
                u8_Key_SW_InvOn_Flag = 1; //“0”表示按键松开，“1”表示按键未松开
                COM_Ctr_Info.INV_Enable_Flag = 0;//关逆变器
            }
        }
        //INV开关按钮松开标志位
        if ( Key_SW_InvOn.out_State == E_KEY_RELEASE) 	
        {
            u8_Key_SW_InvOn_Flag = 0;   //“0”表示按键松开，“1”表示按键未松开			
        }
        
        if(u16_INV_RY1OFF_Count <= 7000)//延时关断INV继电器，放掉储能元件的能量
            u16_INV_RY1OFF_Count++;        
    }
    
    //开逆变输出继电器					
    if ( COM_Ctr_Info.INV_Enable_Flag == 1 && System_ProtectFlag_Info.all == 0 )	
    {        
        u16_INV_RY1OFF_Count = 0;
        INV_RY1_ENABLE;//开启逆变器输出 
    }
    else   	                                  		
    {

        COM_Ctr_Info.INV_Enable_Flag = 0;
        if(u16_INV_RY1OFF_Count>=7000)
            INV_RY1_DISABLE;//开启逆变器输出               
    }    
}



/*************************************************
Description: COM_CloseDrive
Input      : 
Return     : 
Others     : 保护时关闭驱动
*************************************************/
void COM_CloseDrive(void)
{	  
    if (( COM_INITIAL_STATE != State_Context.state_Value ) &&
        ( COM_WAITING_STATE != State_Context.state_Value ) &&
        ( COM_READY_STATE   != State_Context.state_Value ) &&
        (           E_FALSE != System_ProtectFlag_Info.all   ))
    {
        #if OPERATING_MODE == NORMAL_MODE
            
            COM_PWM_Disable();	//关闭PWM输出
            
            INV_RY1_DISABLE;//开启逆变器输出
        
            State_Context.flag.bit.fault_Occur = E_TRUE;
        #endif

    }
    else 
    {
        State_Context.flag.bit.fault_Occur = E_FALSE;	
    }        
}




/*************************************************
Description: User_Divider
Input      : 
Return     : 
Others     : 硬件除法器
*************************************************/
int32_t User_Divider(int32_t dividend, int32_t divisor)
{
    uint32_t quotient;

    DIV->DIVIDEND = dividend;
    DIV->DIVISOR  = divisor;
    while(DIV->STATUS & (1<<8));
    quotient = DIV->QUOTIENT;
    return quotient;
}


/*************************************************
Description: PFC_AC_Vol_FreCalc
Input      : 
Return     : 
Others     : 比较器计算输出电压频率   输出电压与2.5V比较输出连续方波，计算其频率
*************************************************/
int16_t     PFC_TimeCntVal = 0;//周期计数值
uint16_t	PFC_Freq_Time_Cnt = 0;
uint8_t     PFC_flag,PFC_flag_cnt,PFC_flag_cnt1 = 0;//采集周期标记 ，同时计数值清零
extern uint16_t	u16_INV_Freq_Cnt;
void  PFC_AC_Vol_FreCalc(void)
{
    
    //(CMP->COMPMDR) & 0X08 == 0;//表示VCIN0＜比较器0的基准电压，或者比较器0停止运行，该状态位0。  _00_COMP0_FLAG_REFERENCE_0
    //(CMP->COMPMDR) & 0X08 == 0X08;// 表示VCIN0＞比较器0的基准电压，该状态位值为1。  _08_COMP0_FLAG_REFERENCE_1

    if((((CMP->COMPMDR) & 0X08) == 0X08) && PFC_flag == 0)//比较器0中断标志状态值 	
    {                  
        PFC_flag_cnt1 = 0;
        PFC_flag_cnt ++;
        if(PFC_flag_cnt>1)
        {
            INV_Ctrl_Info.PWM_Freq_Init_Temp = TMC->TC;
            TMC->TCCR2 &= (uint8_t)~_01_TMC_COUNTING_START;
            TMC->TC = 0;           
            TMC->TCCR2 |= _01_TMC_COUNTING_START;
            UPS_Ctr_Info.delta_CMP_Val = u16_INV_Freq_Cnt;
            
            PFC_flag_cnt = 0;
            PFC_TimeCntVal = PFC_Freq_Time_Cnt;
            PFC_flag = 1;//采集周期标记 ，开始计数
            PFC_Freq_Time_Cnt = 0;

        }
    }
    else if((((CMP->COMPMDR) & 0X08) == 0) && PFC_flag == 1)//比较器0状态值    
    {    
        PFC_flag_cnt = 0;
        PFC_flag_cnt1++;
        if(PFC_flag_cnt1>1)
        {
       
            PFC_flag_cnt1 = 0; 
            PFC_flag = 0;
        }
    }
		
    PFC_Freq_Time_Cnt++;//时间计数   表示多少个PWM周期
    if (PFC_Freq_Time_Cnt > PFC_START_CHECK_FREQ_UP)
    {
        PFC_TimeCntVal = 0;
        PFC_Freq_Time_Cnt =0;
    }

    PFC_Ctrl_Info.AC_Vol_Freq = PFC_TimeCntVal;
    
    if (PFC_Ctrl_Info.AC_Vol_Freq < 0)
    {
        PFC_Ctrl_Info.AC_Vol_Freq += PFC_START_CHECK_FREQ_UP;
    }
    

}


/*************************************************
Description: COM_UART1_Deal
Input      : 
Return     : 
Others     : 串口1数据处理
*************************************************/
void COM_UART1_Deal(void)
{
    /*------------------------通信数据接收-----------------------------------------------------*/	
    /*---------------------8位数据转换为16位格式------------------------------------------*/
    if(UART1_Info.RXD_Flag == 1)
    {           
        //处理计算CRC校验码
        if ( UART1_Info.RXD_CRC_Cnt <= (UART1_RECE_NUM-3) )
        {                            
           UART1_Info.RXD_CRC_Calc = crc16_modbus(&UART1_Info.RXD_B[UART1_Info.RXD_CRC_Cnt],1 ,UART1_Info.RXD_CRC_Init);
           UART1_Info.RXD_CRC_Init = UART1_Info.RXD_CRC_Calc; 
           UART1_Info.RXD_CRC_Cnt++;
        }
        
        //完成CRC计算后进行CRC校验码判断
        if(UART1_Info.RXD_CRC_Cnt > (UART1_RECE_NUM-3))            
        {       
            //接收的CRC校验码处理
            UART1_Info.RXD_CRC_CkCd =   (UART1_Info.RXD_B[UART1_RECE_NUM-2])+\
                                        (UART1_Info.RXD_B[UART1_RECE_NUM-1]<<8);
            //计算的CRC校验码与接收的CRC校验码作比较
            if(UART1_Info.RXD_CRC_Calc == UART1_Info.RXD_CRC_CkCd)
            {

                for(int i=0; i < UART1_Info.RXD_Len >>1; i++)
                {
                    UART1_Info.RXD_W[i] = UART1_Info.RXD_B[2 * i] + (UART1_Info.RXD_B[2 * i+1] << 8);			
                }
            }
            /*------------------------------------------------------------------------------------*/			
            /*---------------------UART1通信心跳位逻辑--------------------------------------------*/					
            if(UART1_Info.heart_Status == 0)				
            {
                UART1_Info.heart_Status = 1;
            }
            else 																
            {
                UART1_Info.heart_Status = 0;
            }
            /*------------------------------------------------------------------------------------*/			
            /*---------------------UART1接收计数值清零----------------------------------------*/
            UART1_Info.RXD_Flag    = 0;     
            UART1_Info.RXD_Len     = 0;   
            UART1_Info.RXD_CRC_Cnt = 0;
            UART1_Info.RXD_CRC_Init = 0xffff;//初始化CRC寄存器初始值
        }            
    }

        
    if(SysClockBase_ms.sys_1ms == 1)    
    {
        /*------------------------------------------------------------------------------------*/				
        /*---------------------UART1通信心跳监测----------------------------------------------*/        
        COM_Uartx_HeartCheck(&UART1_Info);
    }
    
    /*------------------------------------------------------------------------------------*/				
    /*---------------------UART1通信异常清数据--------------------------------------------*/	
    if(UART1_Info.heart_OK_Status == 0)  ////UART2接收数据通信异常时 RXD0_Status_Heart_OK心跳状态为 0
    {
        if(System_ProtectFlag_Info.all == 0 && INV_Ctrl_Info.mode_Operate == NORMAL_MODE)
        {
            System_ProtectFlag_Info.all |= E_COMMUNICA_ERR; 
        }
        UART1_Info.RXD_W[0] = 0;   //2字节帧头数据；	
        UART1_Info.RXD_W[1] = 0;   //前级工作模式：1-放电；2-充电
        UART1_Info.RXD_W[2] = 0;	//前级故障代码
        UART1_Info.RXD_W[3] = 0;	//前级给定PFC母线电压REF
        UART1_Info.RXD_W[4] = 0;	//前级充电状态：1-充电完成；0-需要充电  
        UART1_Info.RXD_W[5] = 0;
        UART1_Info.RXD_W[6] = 0;   //前级准备OK信号：1-电源准备OK；0-准备 NOK
    }
    
    UARTx_DC_Info.err_Code          = UART1_Info.RXD_W[2];//前级故障代码
    UARTx_DC_Info.mode_State        = UART1_Info.RXD_W[1];//前级工作模式：1-放电；2-充电
    UARTx_DC_Info.ready_State       = UART1_Info.RXD_W[6];//前级准备OK信号：1-电源准备OK；0-准备 NOK
    UARTx_DC_Info.vBus_SetVal       = UART1_Info.RXD_W[3];//前级给定PFC母线电压REF
    UARTx_DC_Info.CHG_FinishState   = UART1_Info.RXD_W[4];//前级充电状态：1-充电完成；0-需要充电
    
    //串口通信，发送数据至DCDC侧
    if(UART1_Info.TXD_Period_Cnt > UART1_Info.TXD_Period_Val)
    {
        INV_DataSend();
        UART1_Info.TXD_Period_Cnt = 0;
    }    
 
}


/*************************************************
Description: COM_UPS_Deal
Input      : 
Return     : 
Others     : 市电是否OK逻辑处理
*************************************************/
void COM_UPS_Deal(void)
{ 
     //市电上电判断  此逻辑放在最后(保证UPS_Ctr_Info.delta_CMP_Val更新在PFC零点附近)，不可移动
//    if( ADSample_Info.PFC_AC_Vol_AD_FIR > PFC_AC_VOL_PEAK_DOWN_OK || \
//        ADSample_Info.PFC_AC_Vol_AD_FIR < (-PFC_AC_VOL_PEAK_DOWN_OK))
    
     if( COM_Ctr_Info.PFC_AC_Vol_OK_Cnt >= COM_Ctr_Info.PFC_AC_Vol_OK_TimeVal)
    {
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_P = 0;//正半周市电接入NOK计数  
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_N = 0;//负半周市电接入NOK计数 
        
        if(PFC_flag ==1 && UPS_Ctr_Info.flag1 == 0&&UPS_Ctr_Info.V_ACIN_OK == 0)
        {                     
            UPS_Ctr_Info.flag1 = 1;
            UPS_Ctr_Info.V_ACIN_OK_Cnt++;
        }
        else if(PFC_flag ==0 && UPS_Ctr_Info.flag1 == 1&&UPS_Ctr_Info.V_ACIN_OK == 0)
        {
            UPS_Ctr_Info.flag1 = 0;
        }
        if(UPS_Ctr_Info.V_ACIN_OK_Cnt>=4)
        {
            UPS_Ctr_Info.V_ACIN_OK = 1;
            UPS_Ctr_Info.V_ACIN_NOK = 0;
        }
    }
    
    //市电掉电判断  此逻辑放在最后(保证UPS_Ctr_Info.delta_CMP_Val更新在PFC零点附近)，不可移动
    if( ADSample_Info.PFC_AC_Vol_AD_FIR >= (-PFC_V_ACIN_P_DN_NOK_4)&& \
        ADSample_Info.PFC_AC_Vol_AD_FIR <= PFC_V_ACIN_P_DN_NOK_4 )
    {         
        if(UPS_Ctr_Info.V_ACIN_NOK_Cnt <= (INV_Ctrl_Info.periodDot_Val>>1))
            UPS_Ctr_Info.V_ACIN_NOK_Cnt++;
    }
    else
    {
        UPS_Ctr_Info.V_ACIN_NOK_Cnt =0;
    }    
    if( (ADSample_Info.PFC_AC_Vol_AD_FIR <= PFC_V_ACIN_P_DN_NOK_8) && \
        (ADSample_Info.PFC_AC_Vol_AD_FIR >= -PFC_V_ACIN_P_DN_NOK_8 ))
    {      
        if(UPS_Ctr_Info.V_ACIN_NOK_Cnt_P <= (INV_Ctrl_Info.periodDot_Val>>2))
            UPS_Ctr_Info.V_ACIN_NOK_Cnt_P++;
    }
    else
    {
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_P = 0;
    }
    
    if( (ADSample_Info.PFC_AC_Vol_AD_FIR >= -PFC_V_ACIN_P_DN_NOK_16)&&\
        (ADSample_Info.PFC_AC_Vol_AD_FIR <= PFC_V_ACIN_P_DN_NOK_16))
    {      
        if(UPS_Ctr_Info.V_ACIN_NOK_Cnt_N <= (INV_Ctrl_Info.periodDot_Val>>3))
            UPS_Ctr_Info.V_ACIN_NOK_Cnt_N++;
    }
    else
    {
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_N =0;
    }

    
    if( UPS_Ctr_Info.V_ACIN_NOK_Cnt_P >= (INV_Ctrl_Info.periodDot_Val>>2) ||\
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_N >= (INV_Ctrl_Info.periodDot_Val>>3) ||\
        UPS_Ctr_Info.V_ACIN_NOK_Cnt   >= (INV_Ctrl_Info.periodDot_Val>>1))
    {
        UPS_Ctr_Info.lock_Phase_Cnt = 0;
        UPS_Ctr_Info.V_ACIN_OK = 0;
        UPS_Ctr_Info.V_ACIN_NOK = 1;
        UPS_Ctr_Info.PWM_Period     = 0;//UPS计算更新的周期
        UPS_Ctr_Info.delta_CMP_Val  = 0;//输出电压与输入电压过零点的CMP点数计数差值
        UPS_Ctr_Info.delta_P        = 0;//输出与输入过零点的差值*50
        UPS_Ctr_Info.delta_T        = 0;//
        
        UPS_Ctr_Info.lock_Phase_OK  = 0;//锁相OK
        UPS_Ctr_Info.lock_Phase_OK_Cnt  = 0;//锁相OK计数
        UPS_Ctr_Info.V_ACIN_OK = 0;//市电接入OK标志
        UPS_Ctr_Info.V_ACIN_OK_Cnt = 0;//市电接入OK计数 
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_P = 0;//正半周市电接入NOK计数  
        UPS_Ctr_Info.V_ACIN_NOK_Cnt_N = 0;//负半周市电接入NOK计数        
        UPS_Ctr_Info.V_ACIN_HYS_ADV= 0;//1：市电波形滞后；2：市电波形超前
        
        UPS_Ctr_Info.flag1  = 0; 
        UPS_Ctr_Info.flag2  = 0; 
        UPS_Ctr_Info.flag3  = 0; 
    }    
    
}

/*************************************************
Description: COM_CHG_INV_Select
Input      : 
Return     : 
Others     : 充电或者放电功能选择
*************************************************/
int PWM_Freq_Init_Temp_cnt = 0;
void COM_CHG_INV_Select(void)
{ 
    if(SysClockBase_ms.sys_Mode_1ms == 1)    
    {
        if( System_ProtectFlag_Info.all == 0 && \
            State_Context.state_Value <= COM_RUN_STATE && \
            PFC_Ctrl_Info.AC_Vol_Freq > PFC_START_CHECK_FREQ_DN && \
            PFC_Ctrl_Info.AC_Vol_Freq < PFC_START_CHECK_FREQ_UP   && \
            PFC_Ctrl_Info.RMS_Vol >= PFC_START_CHECK_AC_VOL_DN_BACK &&\
            COM_Ctr_Info.PFC_FREQ_State == 0) //输入电压范围内时，启用控算法    
        {
            PWM_Freq_Init_Temp_cnt++;
            if(PWM_Freq_Init_Temp_cnt > 4)
            {
                PWM_Freq_Init_Temp_cnt = 0;
                //根据频率变化实时更新工频周期计数
                INV_Ctrl_Info.PWM_Freq_Init_TempFir = (INV_Ctrl_Info.PWM_Freq_Init_Temp*296+INV_Ctrl_Info.PWM_Freq_Init_TempFir*3800)>>12;
            }
            if(COM_Ctr_Info.PFC_FREQ_Cnt < COM_Ctr_Info.PFC_FREQ_TimeVal)
            {
                COM_Ctr_Info.PFC_FREQ_Cnt++;  
            }
            if(COM_Ctr_Info.PFC_FREQ_Cnt >= COM_Ctr_Info.PFC_FREQ_TimeVal)
            {                
                INV_Ctrl_Info.PWM_Freq_Init = User_Divider(INV_Ctrl_Info.periodDot_Val*2000000, INV_Ctrl_Info.PWM_Freq_Init_TempFir);;
                INV_Ctrl_Info.PWM_Period_Init =  (User_Divider(64000000, INV_Ctrl_Info.PWM_Freq_Init)) - 1;    
               
                COM_Ctr_Info.PFC_FREQ_Cnt   = 0;
                COM_Ctr_Info.PFC_FREQ_State = 1;
            }
        }
        if( COM_Ctr_Info.INV_PFC_Mode_Select == 1&&\
            (PFC_Ctrl_Info.RMS_Vol < PFC_START_CHECK_AC_VOL_DN_BACK     ||\
            PFC_Ctrl_Info.AC_Vol_Freq < PFC_START_CHECK_FREQ_DN         ||\
            PFC_Ctrl_Info.AC_Vol_Freq > PFC_START_CHECK_FREQ_UP) )
        {
            COM_Ctr_Info.PFC_FREQ_State     = 0;
            INV_Ctrl_Info.PWM_Freq_Init     = INV_PWM_FREQ;
            INV_Ctrl_Info.PWM_Period_Init   = INV_PWM_PERIOD;            
        }

        //市电接入判断，设定工作模式为PFC状态
        if( System_ProtectFlag_Info.all == 0 && \
            State_Context.state_Value <= COM_RUN_STATE && \
            PFC_Ctrl_Info.RMS_Vol > PFC_START_CHECK_AC_VOL_DN && \
            PFC_Ctrl_Info.RMS_Vol < PFC_START_CHECK_AC_VOL_UP   &&\
            COM_Ctr_Info.PFC_FREQ_State == 1 && \
            (COM_Ctr_Info.INV_PFC_Mode_Select == 1||COM_Ctr_Info.INV_PFC_Mode_Select == 0) && \
            PFC_Ctrl_Info.AC_Vol_Freq > PFC_START_CHECK_FREQ_DN && \
            PFC_Ctrl_Info.AC_Vol_Freq < PFC_START_CHECK_FREQ_UP) //输入电压范围内时，启用控算法              
        {       
            if(COM_Ctr_Info.PFC_AC_Vol_OK_Cnt < COM_Ctr_Info.PFC_AC_Vol_OK_TimeVal)
            {
                COM_Ctr_Info.PFC_AC_Vol_OK_Cnt++;
            }

            if( COM_Ctr_Info.PFC_AC_Vol_OK_Cnt  >= COM_Ctr_Info.PFC_AC_Vol_OK_TimeVal &&\
                UPS_Ctr_Info.V_ACIN_OK          == 1 &&\
                (UPS_Ctr_Info.lock_Phase_OK==1 ||COM_Ctr_Info.INV_Enable_Flag == 0)  )//锁相完成或者未开逆变器
            {   
                INV_START_DISABLE;
                
                //重新进入初始化阶段                     
                COM_PWM_Disable();	//关闭PWM输出、继电器 
      
                PFC_RY2_ENABLE;//UPS继电器动作     PASS 
  
                StartCheck_Flag_Info.bit.AC_Vol_High_OK = E_FALSE;
                StartCheck_Flag_Info.bit.AC_Vol_Low_OK  = E_FALSE;
                StartCheck_Flag_Info.bit.FREQ_High_OK   = E_FALSE;
                StartCheck_Flag_Info.bit.FREQ_Low_OK    = E_FALSE;  
                
                Initial_Deal.flag.bit.Initial_Ok        = E_FALSE;
                Ready_Deal.flag.bit.Ready_Ok            = E_FALSE;
                Run_Deal.flag.bit.OpenDriver_Ok         = E_FALSE;
                
                State_Context.flag.bit.initial_Ok       = E_FALSE;            
                State_Context.flag.bit.ready_Ok         = E_FALSE;
                State_Context.state_Value               = COM_WAITING_STATE;//COM_READY_STATE;
                PFC_Ctrl_Info.vBus_Ref_SS               = PFC_VBUS_REF_INIT_SS;//电压环缓启动参考值给定  
                    
                COM_Ctr_Info.PFC_AC_Vol_OK_Cnt = 0;
                COM_Ctr_Info.INV_PFC_Mode_Select = 2;//检测市电正常工作模式为PFC模式
                                   
            }
        } 
        else
        {
            COM_Ctr_Info.PFC_AC_Vol_OK_Cnt = 0;            
        }    
        
        //逆变工作模式处理
        if( System_ProtectFlag_Info.all == 0            && \
            State_Context.state_Value <= COM_RUN_STATE  && \
            COM_Ctr_Info.INV_Enable_Flag == 1           &&\
            (PFC_Ctrl_Info.RMS_Vol > PFC_START_CHECK_AC_VOL_UP_BACK||\
            PFC_Ctrl_Info.RMS_Vol < PFC_START_CHECK_AC_VOL_DN_BACK ||\
            UPS_Ctr_Info.V_ACIN_NOK == 1)  && \
            (COM_Ctr_Info.INV_PFC_Mode_Select == 0||COM_Ctr_Info.INV_PFC_Mode_Select == 2) ) //输入电压范围内时，启用控算法 
        {
            if(COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt < COM_Ctr_Info.PFC_AC_Vol_NOK_TimeVal)
                COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt++;
            if(COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt >= COM_Ctr_Info.PFC_AC_Vol_NOK_TimeVal|| UPS_Ctr_Info.V_ACIN_NOK == 1)
            {       
                INV_START_DISABLE;
                
                COM_Ctr_Info.PFC_FREQ_State = 0;
                //更新点数  24000Hz/19200Hz = 1.25; 1.25*8 = 10;
                if(PFC_Freq_Time_Cnt > 480)
                    PFC_Freq_Time_Cnt = PFC_Freq_Time_Cnt-480;
                if(COM_Ctr_Info.EPWM_Init_Mode == 2)//在PFC开关频率下测得输入电压频率，需做处理
                {       
                    UPS_Ctr_Info.PFC_CMP_Val = PFC_Freq_Time_Cnt*8 /10;
                }           
                else
                    UPS_Ctr_Info.PFC_CMP_Val    = PFC_Freq_Time_Cnt;//保存输入电压掉电时的CMP点数计数 
                
                //重新进入初始化阶段                     
                //COM_PWM_Disable();	//关闭PWM输出、继电器  
                
                TMM->TMOER1 = _01_TMM_TMIOA0_OUTPUT_DISABLE | _02_TMM_TMIOB0_OUTPUT_DISABLE | _04_TMM_TMIOC0_OUTPUT_DISABLE | _08_TMM_TMIOD0_OUTPUT_DISABLE |
                              _10_TMM_TMIOA1_OUTPUT_DISABLE | _20_TMM_TMIOB1_OUTPUT_DISABLE | _40_TMM_TMIOC1_OUTPUT_DISABLE | _80_TMM_TMIOD1_OUTPUT_DISABLE;
                PORT->P1 &= ~(3<<4) ; //工频管清零
                    
                PFC_RY2_DISABLE;
             
                StartCheck_Flag_Info.bit.vBus_High_OK   = E_FALSE;
                StartCheck_Flag_Info.bit.vBus_Low_OK    = E_FALSE;                 
                
//                    Initial_Deal.flag.bit.Initial_Ok        = E_FALSE;
                Ready_Deal.flag.bit.Ready_Ok            = E_FALSE;
                Run_Deal.flag.bit.OpenDriver_Ok         = E_FALSE;
                
//                    State_Context.flag.bit.initial_Ok       = E_FALSE;            
                State_Context.flag.bit.ready_Ok         = E_FALSE;
                State_Context.state_Value               = COM_WAITING_STATE;
                
                COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt = 0;                    
                COM_Ctr_Info.INV_PFC_Mode_Select = 1;//逆变模式   

                //逆变器状态值判断
                if((ADSample_Info.auxPower_AD_FIR > COM_AUX_POWER_LVP_VAL &&  \
                    ADSample_Info.auxPower_AD_FIR < COM_AUX_POWER_OVP_VAL)) //判断逆变工作电源在开机检测范围内 
                {         
                    INV_START_ENABLE;//发送逆变准备好信号                    
                }                  
            }
        }
        else
        {
            COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt = 0;
        }     


        //设定工作模式为空闲状态
        if( System_ProtectFlag_Info.all == 0 && \
            State_Context.state_Value <= COM_RUN_STATE && \
            COM_Ctr_Info.INV_Enable_Flag == 0           &&\
            (PFC_Ctrl_Info.RMS_Vol > PFC_START_CHECK_AC_VOL_UP_BACK||\
            PFC_Ctrl_Info.RMS_Vol < PFC_START_CHECK_AC_VOL_DN_BACK ||\
            UPS_Ctr_Info.V_ACIN_NOK == 1)  && \
            (COM_Ctr_Info.INV_PFC_Mode_Select == 1||COM_Ctr_Info.INV_PFC_Mode_Select == 2) ) //输入电压范围内时，启用控算法              
        {       
            if(COM_Ctr_Info.NO_Mode_OK_Cnt < COM_Ctr_Info.NO_Mode_OK_TimeVal)
            {
                COM_Ctr_Info.NO_Mode_OK_Cnt++;
            }

            if( COM_Ctr_Info.NO_Mode_OK_Cnt >= COM_Ctr_Info.NO_Mode_OK_TimeVal)//
            {                
                //重新进入初始化阶段                     
                COM_PWM_Disable();	//关闭PWM输出、继电器 
                  
                StartCheck_Flag_Info.bit.AC_Vol_High_OK = E_FALSE;
                StartCheck_Flag_Info.bit.AC_Vol_Low_OK  = E_FALSE;
                StartCheck_Flag_Info.bit.FREQ_High_OK   = E_FALSE;
                StartCheck_Flag_Info.bit.FREQ_Low_OK    = E_FALSE;  
                
                Initial_Deal.flag.bit.Initial_Ok        = E_FALSE;
                Ready_Deal.flag.bit.Ready_Ok            = E_FALSE;
                Run_Deal.flag.bit.OpenDriver_Ok         = E_FALSE;
                
                State_Context.flag.bit.initial_Ok       = E_FALSE;            
                State_Context.flag.bit.ready_Ok         = E_FALSE;
                State_Context.state_Value               = COM_WAITING_STATE;//COM_READY_STATE;
                    
                COM_Ctr_Info.NO_Mode_OK_Cnt = 0;
                COM_Ctr_Info.INV_PFC_Mode_Select = 0;//正常工作模式为空闲模式
                 
                INV_START_DISABLE;
            }
        } 
        else
        {
            COM_Ctr_Info.NO_Mode_OK_Cnt = 0;
        }      
    }

    
    SysClockBase_ms.sys_Mode_1ms = 0;
         
}
/*************************************************
Description: COM_Function
Input      : 
Return     : 
Others     : 用户任务执行
*************************************************/
int32_t PFC_AC_Vol_Freq_temp = 0;
void COM_Function(void)
{  
    //根据频率变化实时更新工频周期计数值
    if (PFC_Ctrl_Info.AC_Vol_Freq >= PFC_START_CHECK_FREQ_DN &&\
        PFC_Ctrl_Info.AC_Vol_Freq <= PFC_START_CHECK_FREQ_UP &&\
        COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE&&\
        COM_RUN_STATE == State_Context.state_Value &&\
        Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE)            
    {        
        if(SysClockBase_ms.sys_1ms == 1)    
        {
            if(PFC_Ctrl_Info.PFC_FreqOK_Cnt <= 1000)  PFC_Ctrl_Info.PFC_FreqOK_Cnt++;                
        }            
        if(PFC_Ctrl_Info.PFC_FreqOK_Cnt >= 1000&&INV_Ctrl_Info.periodDot_Cnt == 0) 
        {
            INV_Ctrl_Info.periodDot_Val         = PFC_Ctrl_Info.AC_Vol_Freq;
        }
    }
    
    
    //功率、电压电流有效值计算
    RMS_PQ_Update(&RMS_PQ_Info);  
    INV_Ctrl_Info.apparent_Power    = RMS_PQ_Info.out_S;//视在功率
    INV_Ctrl_Info.active_Power      = RMS_PQ_Info.out_P;//有功功率
    INV_Ctrl_Info.AC_Vol_RMS        = RMS_PQ_Info.out_RMS_INV_AC_Vol;//
    INV_Ctrl_Info.curLoad_RMS       = RMS_PQ_Info.out_RMS_CurLoad;//
    PFC_Ctrl_Info.RMS_Vol           = RMS_PQ_Info.out_RMS_PFC_AC_Vol;//
    PFC_Ctrl_Info.active_Power      = RMS_PQ_Info.out_P;     
    PFC_Ctrl_Info.RMS_InductorCur   = RMS_PQ_Info.out_RMS_CurInduc;  
    PFC_Ctrl_Info.RMS_LoadCur       = RMS_PQ_Info.out_RMS_CurLoad;      
    
    //LED状态指示
    User_LED_Deal();
    
    //KEY状态处理
    User_Key_Deal();
        
    //串口1数据处理
    COM_UART1_Deal();
    
    //充电或者放电功能选择
    COM_CHG_INV_Select();    
    
    //PWM中断时基
    if(SysClockBase_ms.sys_PWM_Base == 1)
    {
        /*------------------------------------------------------------------------------------*/			
        /*------------------------UART0串口调试-----------------------------------------------*/		
        //User_UART_View();
        SysClockBase_ms.sys_PWM_Base = 0;
    }
}
/*------------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------------*/



