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
#include "user_communication.h"
#include "bat32g139.h"
#include "sys_mcu_header.h"
#include "sys_state_machine.h"
#include "sys_define_param.h"
/***************************************************************************/

uint8_t u8_SendDataDebug[9] = {0};	
/*************************************************
Description: Function_TxSendDebug
Input      : 
Return     : 
Others     : 调试串口数据处理
*************************************************/
#if 0
void Function_TxSendDebug(int32_t data1,int32_t data2,int32_t data3,int32_t data4)
{
    uint8_t  u8_senddataindexdebug = 0;

    u8_senddataarraydebug[0] = (uint8_t)(data1);  u8_senddataarraydebug[1] = (uint8_t)(data1>>8);
    u8_senddataarraydebug[2] = (uint8_t)(data2);  u8_senddataarraydebug[3] = (uint8_t)(data2>>8);
    u8_senddataarraydebug[4] = (uint8_t)(data3);  u8_senddataarraydebug[5] = (uint8_t)(data3>>8);
    u8_senddataarraydebug[6] = (uint8_t)(data4);  u8_senddataarraydebug[7] = (uint8_t)(data4>>8);

    u8_senddataarraydebug[8] = 0;                            //校验字节清零 
    for(u8_senddataindexdebug = 0; u8_senddataindexdebug <= 7; u8_senddataindexdebug++)
    {
        u8_senddataarraydebug[8] += u8_senddataarraydebug[u8_senddataindexdebug];
    }
		
//		DMAVEC->CTRL[0].DMSAR = (uint32_t)(u8_senddataarraydebug+1);
    DMAVEC->CTRL[0].DMACT = 8;                                      //传输8个数据
//    DMA->DMAEN1 |= 1<<6;   //uart1                                  //使能传输(UART1)
      DMA->DMAEN1 |= 1<<4;   //uart0  
    SCI0->TXD0 = u8_senddataarraydebug[0]; 		
}

#else
void Function_TxSendDebug(int32_t data1,int32_t data2,int32_t data3,int32_t data4)
{
    static uint8_t  u8_SendDataIndexDebug = 0;

    if(u8_SendDataIndexDebug < 8)
       u8_SendDataDebug[8] += u8_SendDataDebug[u8_SendDataIndexDebug];

    SCI0->TXD0 = u8_SendDataDebug[u8_SendDataIndexDebug];

    if(++u8_SendDataIndexDebug >= 9)
    {
        u8_SendDataIndexDebug = 0;
        u8_SendDataDebug[8]  = 0;
    }
    if(u8_SendDataIndexDebug ==0)
    {
        u8_SendDataDebug[0] = (uint8_t)(data1);
        u8_SendDataDebug[1] = (uint8_t)(data1>>8);        
    }
    else if(u8_SendDataIndexDebug ==2)
    { 
        u8_SendDataDebug[2] = (uint8_t)(data2); 
        u8_SendDataDebug[3] = (uint8_t)(data2>>8);
    }
    else if(u8_SendDataIndexDebug ==4)
    { 
        u8_SendDataDebug[4] = (uint8_t)(data3);
        u8_SendDataDebug[5] = (uint8_t)(data3>>8);
    }

    else if(u8_SendDataIndexDebug ==6)
    { 
        u8_SendDataDebug[6] = (uint8_t)(data4); 
        u8_SendDataDebug[7] = (uint8_t)(data4>>8);
    }    
}
#endif


/*************************************************
Description: crc16_modbus CRC校验 
Poly        : 0x8005
Init        : 0xFFFF
Refin       : True
Refout      : True
Xorout      : 0x0000
Others      : CRC-16/MODBUS       x16+x15+x2+1
*************************************************/
uint16_t crc16_modbus(uint8_t *data, uint16_t length, uint16_t CRC_Init)
{
    uint8_t i;

    while(length--)
    {
        CRC_Init ^= *data++;            // crc ^= *data; data++;
        for (i = 0; i < 8; ++i)
        {
            if (CRC_Init & 1)
                CRC_Init = (CRC_Init >> 1) ^ 0xA001;        // 0xA001 = reverse 0x8005
            else
                CRC_Init = (CRC_Init >> 1);
        }
    }
    return CRC_Init;
}


/*************************************************
Description: COM_Uartx_HeartCheck
Input      : 
Return     : 
Others     : UARTx心跳监测
*************************************************/
void COM_Uartx_HeartCheck(UARTx_Var_t *uart_Info)
{
    int Heart_Value = uart_Info->heart_Val;
    
    /*------------------------------------------------------------------------------------*/
    /*---------------------UARTx接收数据通信状态位计数------------------------------------*/			
    if(uart_Info->heart_Status == 1)//心跳位为1时计数值
    {
        uart_Info->heart0_Cnt = 0;				
        if(uart_Info->heart1_Cnt <= Heart_Value)					
        {
            uart_Info->heart1_Cnt ++;
        }
    }
    else if(uart_Info->heart_Status == 0 )//心跳位为0时计数值
    {
        uart_Info->heart1_Cnt = 0;				
        if(uart_Info->heart0_Cnt <= Heart_Value)					
        {
            uart_Info->heart0_Cnt ++;
        }
    }		
        
    /*------------------------------------------------------------------------------------*/				
    /*---------------------UARTx通信心跳位逻辑判断处理------------------------------------*/	
    if(uart_Info->heart0_Cnt >= Heart_Value || uart_Info->heart1_Cnt >= Heart_Value)  //PWM中断周期为20us * 200 = 4ms
    {
        uart_Info->heart_OK_Status =0; //接收数据通信异常时Status_Heart_OK状态为 0
    }
    else 
    {
        uart_Info->heart_OK_Status = 1;//接收数据通信正常时Status_Heart_OK状态为 1
    }
}


/*************************************************
Description: UART1_INV_DataSend
Input      : 
Return     : 
Others     : 逆变侧数据发送处理
*************************************************/  
#if 0
void UART1_INV_DataSend(int32_t *tx_buf)
{
    uint8_t data_temp;
    
    //更新数据
    if( UART1_Info.TXD_Len==0||\
        UART1_Info.TXD_Len==2||\
        UART1_Info.TXD_Len==4||\
        UART1_Info.TXD_Len==6||\
        UART1_Info.TXD_Len==8||\
        UART1_Info.TXD_Len==10||\
        UART1_Info.TXD_Len==12) //16位数据格式拆分为两个8位数据格式
    {
        UART1_Info.TXD_B[UART1_Info.TXD_Len    ] = (uint8_t)( tx_buf[UART1_Info.TXD_Len>>1] );  
        UART1_Info.TXD_B[UART1_Info.TXD_Len + 1] = (uint8_t)( tx_buf[UART1_Info.TXD_Len>>1] >> 8 );	 
    }
    
	if((SCI0->SSR00 & (_0040_SCI_UNDER_EXECUTE | _0020_SCI_VALID_STORED)) == 0)
	{
        data_temp= UART1_Info.TXD_B[UART1_Info.TXD_Len];
            
        //CRC校验码获得处理
        if(UART1_Info.TXD_Len < (UART1_SEND_NUM-2))
        {           
            UART1_Info.TXD_CRC_Calc = crc16_modbus(&data_temp,1,UART1_Info.TXD_CRC_Init ); 
            UART1_Info.TXD_CRC_Init = UART1_Info.TXD_CRC_Calc;          
            UART1_Info.TXD_B[ UART1_SEND_NUM-2 ]   = (uint8_t)( UART1_Info.TXD_CRC_Calc );
            UART1_Info.TXD_B[ UART1_SEND_NUM-1 ]   = (uint8_t)( UART1_Info.TXD_CRC_Calc >> 8 );
        }
 
        DMAVEC->CTRL[2].DMACT = 15;                                      //传输15个数据
        DMA->DMAEN1 |= 1<<6;   //uart1                                  //使能传输(UART1)
        
		SCI0->TXD1 = data_temp;  //操作UART1的数据发送寄存器，把数据依次发送完成
		if(++UART1_Info.TXD_Len >= UART1_SEND_NUM )  //发送数据计数，随后一个数据发送完成后，计数值需清零，保证循环发送数据
        {
            UART1_Info.TXD_Len = 0;
            UART1_Info.TXD_CRC_Init = 0xffff;//CRC初始值给定
        }
        
	}
}
#else
void UART1_INV_DataSend(int32_t *tx_buf)
{
    uint8_t data_temp;
    
    //更新数据
    if( UART1_Info.TXD_Len==0||\
        UART1_Info.TXD_Len==2||\
        UART1_Info.TXD_Len==4||\
        UART1_Info.TXD_Len==6||\
        UART1_Info.TXD_Len==8||\
        UART1_Info.TXD_Len==10||\
        UART1_Info.TXD_Len==12) //16位数据格式拆分为两个8位数据格式
    {
        UART1_Info.TXD_B[UART1_Info.TXD_Len    ] = (uint8_t)( tx_buf[UART1_Info.TXD_Len>>1] );  
        UART1_Info.TXD_B[UART1_Info.TXD_Len + 1] = (uint8_t)( tx_buf[UART1_Info.TXD_Len>>1] >> 8 );	 
    }
    
	if((SCI0->SSR00 & (_0040_SCI_UNDER_EXECUTE | _0020_SCI_VALID_STORED)) == 0)
	{
        data_temp= UART1_Info.TXD_B[UART1_Info.TXD_Len];
        
        //CRC校验码获得处理
        if(UART1_Info.TXD_Len < (UART1_SEND_NUM-2))
        {           
            UART1_Info.TXD_CRC_Calc = crc16_modbus(&data_temp,1,UART1_Info.TXD_CRC_Init ); 
            UART1_Info.TXD_CRC_Init = UART1_Info.TXD_CRC_Calc;          
            UART1_Info.TXD_B[ UART1_SEND_NUM-2 ]   = (uint8_t)( UART1_Info.TXD_CRC_Calc );
            UART1_Info.TXD_B[ UART1_SEND_NUM-1 ]   = (uint8_t)( UART1_Info.TXD_CRC_Calc >> 8 );
        }
        
		SCI0->TXD1 = data_temp;  //操作UART1的数据发送寄存器，把数据依次发送完成
		if(++UART1_Info.TXD_Len >= UART1_SEND_NUM )  //发送数据计数，随后一个数据发送完成后，计数值需清零，保证循环发送数据
        {
            UART1_Info.TXD_Len = 0;
            UART1_Info.TXD_CRC_Init = 0xffff;//CRC初始值给定
        }
	}
}
	#endif
/*************************************************
Description: INV_DataSend
Input      : 
Return     : 
Others     : 逆变器数据发送给升压侧
*************************************************/  
void INV_DataSend(void)
{
    if(COM_Ctr_Info.INV_PFC_Mode_Select == INV_MODE)//INV模式：放电
    {
        /*------------------------------------------------------------------------------------*/			
        /*------------------发送逆变器数据给升压控制板----------------------------------------*/ 
        //逆变器状态值判断
        if((ADSample_Info.auxPower_AD_FIR > COM_AUX_POWER_LVP_VAL &&  \
            ADSample_Info.auxPower_AD_FIR < COM_AUX_POWER_OVP_VAL)&& \
            (System_ProtectFlag_Info.all == 0) ) //判断逆变工作电源在开机检测范围内 
        {         
            UART1_Info.TXD_W[6] = 0;//工作电源状态OK为1
            INV_START_ENABLE;//发送逆变准备好信号

        }
        else 
        {            
            UART1_Info.TXD_W[6] = 0;//
            INV_START_DISABLE;
        }
        UART1_Info.TXD_W[0] = 0x55aa;//2字节帧头
        UART1_Info.TXD_W[1] = COM_Ctr_Info.INV_PFC_Mode_Select ; //逆变工作模式或者PFC工作模式    
        UART1_Info.TXD_W[2] = System_ProtectFlag_Info.all;//故障代码
        UART1_Info.TXD_W[3] = INV_Ctrl_Info.AC_Vol_RMS;	//负载电流: 实际电流 = ADSample_Info.Inv_Cur_RMS / 256 *2
        UART1_Info.TXD_W[4] = INV_Ctrl_Info.active_Power;	//负载功率  
        UART1_Info.TXD_W[5] = INV_Ctrl_Info.vBus;	//
    }
    else if(COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE)//PFC模式：充电
    {
//        if( COM_RUN_STATE == State_Context.state_Value && \
//            ADSample_Info.vBus_AD_FIR >= PFC_VBUS_READY_OK_MIN && 
//            ADSample_Info.vBus_AD_FIR <= PFC_VBUS_READY_OK_MAX)
        
        if( COM_RUN_STATE == State_Context.state_Value && \
            ADSample_Info.vBus_AD_FIR >= PFC_VBUS_READY_OK_MIN )      
        {
            UART1_Info.TXD_W[6] = 1;//
            INV_START_DISABLE;
        }
        else
        {
            UART1_Info.TXD_W[6] = 0;//
            INV_START_DISABLE;
        }
        
        
        UART1_Info.TXD_W[0] = 0x55aa;//2字节帧头
        UART1_Info.TXD_W[1] = COM_Ctr_Info.INV_PFC_Mode_Select ; //逆变工作模式或者PFC工作模式    
        UART1_Info.TXD_W[2] = System_ProtectFlag_Info.all;//故障代码
        UART1_Info.TXD_W[3] = 0;	//
        UART1_Info.TXD_W[4] = 0;	//  
        UART1_Info.TXD_W[5] = INV_Ctrl_Info.vBus;	//     
    }
    else if(COM_Ctr_Info.INV_PFC_Mode_Select == FREE_MODE)//FREE模式：空闲等待模式
    {
        INV_START_DISABLE;
        UART1_Info.TXD_W[0] = 0x55aa;//2字节帧头
     
        UART1_Info.TXD_W[1] = COM_Ctr_Info.INV_PFC_Mode_Select ; //逆变工作模式或者PFC工作模式    
        UART1_Info.TXD_W[2] = System_ProtectFlag_Info.all;//故障代码
        UART1_Info.TXD_W[3] = 0;	//
        UART1_Info.TXD_W[4] = 0;	//  
        UART1_Info.TXD_W[5] = INV_Ctrl_Info.vBus;	// 
        UART1_Info.TXD_W[6] = 0;	//         
    }
    
    //调用UART1的发送数据格式        
    UART1_INV_DataSend(UART1_Info.TXD_W);     
}


/*************************************************
Description: User_UART_View
Input      : 
Return     : 
Others     : 用于串口调试
*************************************************/
extern int32_t DCIM_value,correct_DCIM_value;
extern uint16_t	PFC_Freq_Time_Cnt;
extern int InducCur_temp,InducCur_Cnt,InducCur_Buffer[50];
extern uint8_t PFC_Reverse_Flag ; //过零点换向标志

extern uint8_t     UPS_HYS_ADV,PFC_flag,INV_flag,UPS_FINISH_flag;

extern const short int Sine_Table_50Hz[];
extern const short int Sine_Table_60Hz[];
extern uint16_t	u16_INV_Freq_Cnt;
extern int16_t Short_Count,Short_Count1;
extern uint8_t PFC_pos_neg_flag;//正负半周标志
extern int INV_AD_Sum,PFC_AD_Sum;
extern int flag_init;
int inv_freq_temp = 0;
 extern int virtual_Res_Coeff_temp;
void User_UART_View(void)
{
    /*------------------------------------------------------------------------------------*/			
    /*---------------------UART0串口调试--------------------------------------------------*/					
    //Function_TxSendDebug( ADSample_Info.Inv_Cur_Peak, ADSample_Info.Load_Cur_Peak,s16_Capture_Vol_Fre,System_Power_Info.Active_Power_Total);//
    //Function_TxSendDebug( ADSample_Info.Power_AuxVcc_AD, ADSample_Info.AC_Vol_AD_FIR,System_ProtectFlag_Info.all,EPWM_DUTY);//
    //Function_TxSendDebug( State_Context.state_Value*1000,u16_InverterDataBuffer[0]* 1000, ADSample_Info.Bus_Vol_Filiter_AD,Plus_Count);//
    //Function_TxSendDebug(INV_MOS_Check_Info.vBus_Up_Limit,RMS_PQ_Info.out_RMS_CurInduc, RMS_PQ_Info.out_RMS_AC_Vol, System_ProtectFlag_Info.all);//

    //Function_TxSendDebug(RMS_PQ_Info.out_P,RMS_PQ_Info.out_RMS_CurInduc, RMS_PQ_Info.out_RMS_AC_Vol, System_ProtectFlag_Info.all);//
    //Function_TxSendDebug(AD_Correct_CurLoad.out_Val, ADSample_Info.AC_Vol_AD_FIR,ADSample_Info.curLoad_AD_FIR, ADSample_Info.curInduc_AD_FIR);//
    //Function_TxSendDebug(ADSample_Info.vBus_AD, ADSample_Info.AC_Vol_AD_FIR,RMS_PQ_Info.out_RMS_AC_Vol, System_ProtectFlag_Info.all);//

    //Function_TxSendDebug(PFC_PID_Vol.out,INV_AD_Sum>>1 , ADSample_Info.PFC_AC_Vol_AD_FIR ,ADSample_Info.INV_AC_Vol_AD_FIR);//
    //Function_TxSendDebug(ADSample_Info.curInduc_AD_FIR,  PFC_Ctrl_Info.RMS_Vol>>1, ADSample_Info.PFC_AC_Vol_AD_FIR ,StartCheck_Flag_Info.all);//

     //Function_TxSendDebug( ADSample_Info.curInduc_AD_FIR, ADSample_Info.curLoad_AD_FIR, AD_Correct_CurInduc.out_Val,AD_Correct_CurLoad.out_Val);//
     //Function_TxSendDebug( ADSample_Info.INV_AC_Vol_AD_FIR, ADSample_Info.PFC_AC_Vol_AD_FIR, INV_AD_Correct_AC_Vol.out_Val,PFC_AD_Correct_AC_Vol.out_Val);//

    //Function_TxSendDebug(INV_Ctrl_Info.periodDot_Val,ADSample_Info.PFC_AC_Vol_AD,RMS_PQ_Info.out_RMS_PFC_AC_Vol, PFC_Ctrl_Info.AC_Vol_Freq);//

    //Function_TxSendDebug(PFC_Ctrl_Info.DCDC_CHG_Out,PFC_PID_Vol.fdb , PFC_Ctrl_Info.PWM_Duty,State_Context.state_Value*1000);//
    //Function_TxSendDebug(PFC_Ctrl_Info.RMS_InductorCur,ADSample_Info.INV_AC_Vol_AD_FIR, PFC_Ctrl_Info.PWM_Duty,State_Context.state_Value*1000);//
    //Function_TxSendDebug(StartCheck_Flag_Info.all,ADSample_Info.INV_AC_Vol_AD_FIR, ADSample_Info.vBus_AD_FIR,State_Context.state_Value*1000);//
   // Function_TxSendDebug(UART1_Info.dataBuffer[0],COM_Ctr_Info.INV_PFC_Mode_Select,StartCheck_Flag_Info.all,State_Context.state_Value*1000);//

    //Function_TxSendDebug(INV_Ctrl_Info.AC_Vol_Freq,INV_Ctrl_Info.periodDot_Val,RMS_PQ_Info.out_RMS_PFC_AC_Vol, PFC_Ctrl_Info.AC_Vol_Freq);//
    //Function_TxSendDebug(PFC_Freq_Time_Cnt , INV_TimeCntVal ,ADSample_Info.INV_AC_Vol_AD_FIR,ADSample_Info.PFC_AC_Vol_AD_FIR);//
    //Function_TxSendDebug(PFC_Freq_Time_Cnt , u16_INV_Freq_Cnt ,INV_flag*500,PFC_flag*500);//

    //Function_TxSendDebug(PFC_Freq_Time_Cnt , u16_INV_Freq_Cnt ,ADSample_Info.INV_AC_Vol_AD_FIR,ADSample_Info.PFC_AC_Vol_AD_FIR);//
    
    //Function_TxSendDebug(UPS_Ctr_Info.delta_P , UPS_Ctr_Info.lock_Phase_OK_Cnt*100 +COM_Ctr_Info.PFC_FREQ_State*500,COM_Ctr_Info.PFC_AC_Vol_OK_Cnt,PFC_Ctrl_Info.AC_Vol_Freq);//    
 
    //Function_TxSendDebug(UART1_Info.recv_Flag*1000 , test_temp1*10,UART1_Info.recv_CRC_Cnt*100,test_temp*100);//    
 
    //Function_TxSendDebug(INV_Ctrl_Info.PWM_Period_Init , INV_Ctrl_Info.PWM_Freq_Init ,INV_Ctrl_Info.PWM_Freq_Init_TempFir>>1,PFC_Ctrl_Info.AC_Vol_Freq);//    
//        UPS_Ctr_Info.delta_P       UPS_Ctr_Info.lock_Phase_OK*1000+PFC_flag*500
//        UPS_Ctr_Info.PWM_Period           
//INV_Zero_Switch_Info.test_RMS
    //Function_TxSendDebug(RMS_PQ_Info.sum_PFC_AC_Vol>>10, PFC_Ctrl_Info.RMS_Vol ,RMS_PQ_Info.PFC_AC_Vol_Peak,PFC_Ctrl_Info.AC_Vol_Freq+ (UPS_Ctr_Info.V_ACIN_HYS_ADV*1000) );//    
    //Function_TxSendDebug(AD_Correct_Vref.out_Val, INV_Ctrl_Info.periodDot_Val , PFC_Ctrl_Info.RMS_Vol ,ADSample_Info.INV_AC_Vol_AD_FIR );//    

    //Function_TxSendDebug(RMS_PQ_Info.out_RMS_INV_AC_Vol,RMS_PQ_Info.out_P, RMS_PQ_Info.out_S, RMS_PQ_Info.out_RMS_CurInduc);//
    //Function_TxSendDebug(ADSample_Info.PFC_AC_Vol_AD_FIR,ADSample_Info.INV_AC_Vol_AD_FIR, RMS_PQ_Info.out_RMS_PFC_AC_Vol,DCDC_WORK_STATE*300+State_Context.state_Value*1000);//
    //Function_TxSendDebug(ADSample_Info.PFC_AC_Vol_AD_FIR,ADSample_Info.INV_AC_Vol_AD_FIR, PFC_Freq_Time_Cnt, PFC_Ctrl_Info.AC_Vol_Freq+PFC_flag*500);//


    //Function_TxSendDebug(State_Context.state_Value*1000 ,COM_Ctr_Info.INV_PFC_Mode_Select*1000,ADSample_Info.PFC_AC_Vol_AD_FIR,0);//    

    //Function_TxSendDebug(State_Context.state_Value*1000+INV_Ctrl_Info.periodDot_Val ,RMS_PQ_Info.dot_Reciprocal,PFC_Ctrl_Info.RMS_Vol,INV_Ctrl_Info.AC_Vol_RMS);//    
  
    //Function_TxSendDebug(State_Context.state_Value*1000 + INV_Zero_Switch_Info.short_Start_Cnt+INV_Ctrl_Info.short_Start_Flag*500 ,INV_Zero_Switch_Info.test_RMS+INV_Zero_Switch_Info.switch_Mode*1000,INV_Ctrl_Info.AC_Vol_RMS,INV_Zero_Switch_Info.test_short_cnt);//    
    //Function_TxSendDebug(State_Context.state_Value*1000+INV_Ctrl_Info.test_Cnt ,COM_Ctr_Info.INV_PFC_Mode_Select*1000+UPS_Ctr_Info.lock_Phase_OK*500,INV_Zero_Switch_Info.reverse_Flag*500+INV_Zero_Switch_Info.pos_Neg_Flag*1000,INV_Ctrl_Info.AC_Vol_RMS);//    
                
    //Function_TxSendDebug(State_Context.state_Value*1000+INV_Ctrl_Info.test_Cnt ,COM_Ctr_Info.INV_PFC_Mode_Select*1000+UPS_Ctr_Info.lock_Phase_OK*500,INV_Zero_Switch_Info.reverse_Flag*500+INV_Zero_Switch_Info.pos_Neg_Flag*1000,INV_Ctrl_Info.AC_Vol_RMS);//    

    //Function_TxSendDebug(State_Context.state_Value*1000,COM_Ctr_Info.INV_PFC_Mode_Select*1000 +UPS_Ctr_Info.V_ACIN_NOK*500, PFC_Ctrl_Info.RMS_Vol ,PFC_Ctrl_Info.DCDC_CHG_State*1000+COM_Ctr_Info.PFC_AC_Vol_NOK_Cnt);//
    //Function_TxSendDebug(State_Context.state_Value*1000,ADSample_Info.INV_AC_Vol_AD_FIR, PFC_Ctrl_Info.RMS_Vol ,ADSample_Info.PFC_AC_Vol_AD_FIR);//

    //Function_TxSendDebug(INV_AD_Correct_AC_Vol.out_Val,PFC_AD_Correct_AC_Vol.out_Val,AD_Correct_CurLoad.out_Val,AD_Correct_CurInduc.out_Val);//

    //Function_TxSendDebug(INV_PID_Cur.ref,INV_PID_Cur.fdb,INV_PID_Cur.out,INV_PID_Cur.ui);//
    //Function_TxSendDebug(INV_PID_Vol.ref,INV_PID_Vol.fdb,INV_PID_Vol.out,INV_PID_Vol.ui);//
    
    //Function_TxSendDebug(INV_PID_Vol.ref,INV_PID_Vol.fdb,INV_PID_Cur.ref,INV_PID_Cur.fdb);//

    //Function_TxSendDebug(RMS_PQ_Info.out_RMS_INV_AC_Vol,INV_PID_Vol.fdb,INV_PID_Cur.ref,INV_PID_Cur.fdb);//
   
    //Function_TxSendDebug(INV_Ctrl_Info.AC_Vol_Peak,Sine_Table_50Hz[INV_Ctrl_Info.periodDot_Cnt],INV_PID_Cur.ref,INV_PID_Cur.fdb);//
    
    //Function_TxSendDebug(INV_Ctrl_Info.curInduc_Peak,INV_PID_Vol.fdb,INV_PID_DCIM.fdb,INV_PID_DCIM.out);//
    //Function_TxSendDebug(ADSample_Info.INV_AC_Vol_AD_FIR,ADSample_Info.PFC_AC_Vol_AD_FIR,RMS_PQ_Info.out_RMS_PFC_AC_Vol,INV_Ctrl_Info.periodDot_Val);//

    //Function_TxSendDebug(COM_Ctr_Info.INV_PFC_Mode_Select*1000,State_Context.state_Value*1000,ADSample_Info.PFC_AC_Vol_AD_FIR,UPS_Ctr_Info.V_ACIN_NOK*1000);//

    //Function_TxSendDebug(COM_Ctr_Info.INV_PFC_Mode_Select*1000,State_Context.state_Value*1000,virtual_Res_Coeff_temp,UPS_Ctr_Info.V_ACIN_NOK*1000);//

//    Function_TxSendDebug(AD_Correct_V_ACOUT.Flag.bit.ADRef_Correct_Ok+\
//    AD_Correct_V_ACIN.Flag.bit.ADRef_Correct_Ok*10+\
//    AD_Correct_I_Induc.Flag.bit.ADRef_Correct_Ok*100+\
//    AD_Correct_I_Load.Flag.bit.ADRef_Correct_Ok+\
//    AD_Correct_Vref.Flag.bit.ADRef_Correct_Ok*1000,State_Context.state_Value*1000,ADSample_Info.auxPower_AD_FIR,StartCheck_Flag_Info.all);//



        
}
