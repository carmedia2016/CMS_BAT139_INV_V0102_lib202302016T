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
Description: COM_Vref_Sample
Input      : 
Return     : 
Others     : 基准电压2.5V采样
*************************************************/
void COM_Vref_Sample(void)
{
    //ANI4 基准电压2.5V采样
    ADC->ADS = ADC_CHANNEL_4; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.ref_AD = ADC->ADCR;  // 读取12位A/D转换结果
    ADSample_Info.ref_AD_Fir = (ADSample_Info.ref_AD_Fir * 1593 >> 12) + (ADSample_Info.ref_AD* 2503 >> 12);

    if ( E_FALSE == AD_Correct_Vref.Flag.bit.ADRef_Correct_Ok )
    {
        AD_Correct_Vref.sum_Cnt++;
        AD_Correct_Vref.sum += ADSample_Info.ref_AD_Fir;
        if ( AD_Correct_Vref.sum_Cnt >= 1024 )
        {
            AD_Correct_Vref.out_Val = AD_Correct_Vref.sum >> 10;
            AD_Correct_Vref.sum_Cnt = 0;
            AD_Correct_Vref.sum     = 0;
            
            if (( AD_Correct_Vref.out_Val < AD_Correct_Vref.up_Limit   ) &&\
                ( AD_Correct_Vref.out_Val > AD_Correct_Vref.dn_Limit ))
            {
                AD_Correct_Vref.Flag.bit.ADRef_Correct_Ok = E_TRUE;
            }
        }
    }	
}

 
/*************************************************
Description: COM_CurSample
Input      : 
Return     : 
Others     : 该处使用了电容电流重构技术
                     u(k) - u(k-1)
            ic = C * --------------
                          Ts
			 考虑到输出电压采样可能的干扰，重构后使用低通滤波器进行滤波处理
*************************************************/
void COM_CurSample(void)
{
    //ANI8 输出电感电流采样  获取ANI15通道值
    ADC->ADS = ADC_CHANNEL_8; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.curInduc_AD = ADC->ADCR;  // 读取12位A/D转换结果

    //ANI3 输出负载电流采样  获取ANI7通道值
    ADC->ADS = ADC_CHANNEL_3; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.curLoad_AD =  ADC->ADCR;  // 负载电流与电感电流相位相反，使用时注意

    //偏置值校正
    if ( E_FALSE == AD_Correct_I_Induc.Flag.bit.ADRef_Correct_Ok )
    {
        AD_Correct_I_Induc.sum_Cnt++;
        AD_Correct_I_Induc.sum += ADSample_Info.curInduc_AD;				
        if ( AD_Correct_I_Induc.sum_Cnt >= 128 )
        {
            AD_Correct_I_Induc.out_Val   = AD_Correct_I_Induc.sum >> 7;
            AD_Correct_I_Induc.sum_Cnt = 0;
            AD_Correct_I_Induc.sum     = 0;
            

            if (( AD_Correct_I_Induc.out_Val < AD_Correct_I_Induc.up_Limit   ) || \
                ( AD_Correct_I_Induc.out_Val > AD_Correct_I_Induc.dn_Limit ))
            {
                AD_Correct_I_Induc.Flag.bit.ADRef_Correct_Ok = E_TRUE;
            }	
        }
    }
    
    if ( E_FALSE == AD_Correct_I_Load.Flag.bit.ADRef_Correct_Ok )
    {
        AD_Correct_I_Load.sum_Cnt++;
        AD_Correct_I_Load.sum += ADSample_Info.curLoad_AD;				
        if ( AD_Correct_I_Load.sum_Cnt >= 128 )
        {
            AD_Correct_I_Load.out_Val   = AD_Correct_I_Load.sum >> 7;
            AD_Correct_I_Load.sum_Cnt = 0;
            AD_Correct_I_Load.sum     = 0;
            

            if (( AD_Correct_I_Load.out_Val < AD_Correct_I_Load.up_Limit   ) && \
                ( AD_Correct_I_Load.out_Val > AD_Correct_I_Load.dn_Limit ))
            {
                AD_Correct_I_Load.Flag.bit.ADRef_Correct_Ok = E_TRUE;
            }	
        }        
    }

    //电感电流数据处理
    ADSample_Info.curInduc_Hold = ADSample_Info.curInduc_AD - AD_Correct_Vref.out_Val; //减去偏置电压
    ADSample_Info.curInduc_AD_FIR = (ADSample_Info.curInduc_AD_FIR * 593 >> 12) + (ADSample_Info.curInduc_Hold * 3503 >> 12);

    //负载电流数据处理
    ADSample_Info.curLoad_Hold = ADSample_Info.curLoad_AD - AD_Correct_Vref.out_Val; //减去偏置电压
    ADSample_Info.curLoad_AD_FIR = (ADSample_Info.curLoad_AD_FIR * 593 >> 12) + (ADSample_Info.curLoad_Hold * 3503 >> 12);	 

	
}  


/*************************************************
Description: COM_VolSample
Input      : 
Return     : 
Others     : 母线电压、输出电压采样及数据处理
*************************************************/
int ad_ad_cnt = 0;
int PFC_AD_Buff[128] = {0};
int INV_AD_Buff[128] = {0};
int INV_AD_Sum,PFC_AD_Sum,INV_AD_Cnt,PFC_AD_Cnt = 0;
void COM_VolSample(void)
{
    //ANI7 BUS电压采样
    ADC->ADS = ADC_CHANNEL_7; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.vBus_AD = ADC->ADCR;  // 读取12位A/D转换结果

    //母线电压数据处理		
    ADSample_Info.vBus_Hold = DFILTER(1,ADSample_Info.vBus_AD,ADSample_Info.vBus_Hold);
    ADSample_Info.vBus_AD_FIR = ADSample_Info.vBus_Hold >> 16;		
    
    //ANI10 PFC输入交流电压采样
    ADC->ADS = ADC_CHANNEL_10; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.PFC_AC_Vol_AD = ADC->ADCR ;  // 读取12位A/D转换结果
	
    if ( E_FALSE == AD_Correct_V_ACIN.Flag.bit.ADRef_Correct_Ok )
    {
        AD_Correct_V_ACIN.sum_Cnt++;
        AD_Correct_V_ACIN.sum += ADSample_Info.PFC_AC_Vol_AD;
        if ( AD_Correct_V_ACIN.sum_Cnt >= 768 )
        {
            AD_Correct_V_ACIN.out_Val = AD_Correct_V_ACIN.sum*1365 >> 20;//未开电源锁，直接上市电时，市电采样校准处理
            AD_Correct_V_ACIN.sum_Cnt = 0;
            AD_Correct_V_ACIN.sum     = 0;
            
            if (( AD_Correct_V_ACIN.out_Val < AD_Correct_V_ACIN.up_Limit   ) &&\
                ( AD_Correct_V_ACIN.out_Val > AD_Correct_V_ACIN.dn_Limit ))
            {
                AD_Correct_V_ACIN.Flag.bit.ADRef_Correct_Ok = E_TRUE;
            }
        }
    }

    //PFC输入电压数据处理	
    ADSample_Info.PFC_AC_Vol_Hold = (ADSample_Info.PFC_AC_Vol_AD - AD_Correct_Vref.out_Val);//减去偏置电压
    ADSample_Info.PFC_AC_Vol_AD_FIR = (ADSample_Info.PFC_AC_Vol_AD_FIR * 1596 + ADSample_Info.PFC_AC_Vol_Hold * 2500)>> 12;	


    
    //ANI9 逆变器输出交流电压采样
    ADC->ADS = ADC_CHANNEL_9; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.INV_AC_Vol_AD = ADC->ADCR ;  // 读取12位A/D转换结果
	
    
    if ( E_FALSE == AD_Correct_V_ACOUT.Flag.bit.ADRef_Correct_Ok )
    {
        AD_Correct_V_ACOUT.sum_Cnt++;
        AD_Correct_V_ACOUT.sum += ADSample_Info.INV_AC_Vol_AD;
        if ( AD_Correct_V_ACOUT.sum_Cnt >= 128 )
        {
            AD_Correct_V_ACOUT.out_Val = AD_Correct_V_ACOUT.sum >> 7;
            AD_Correct_V_ACOUT.sum_Cnt = 0;
            AD_Correct_V_ACOUT.sum     = 0;
            
            if (( AD_Correct_V_ACOUT.out_Val < AD_Correct_V_ACOUT.up_Limit   ) &&\
                ( AD_Correct_V_ACOUT.out_Val > AD_Correct_V_ACOUT.dn_Limit ))
            {
                AD_Correct_V_ACOUT.Flag.bit.ADRef_Correct_Ok = E_TRUE;
            }
        }
    }

    //输出电压数据处理	
    ADSample_Info.INV_AC_Vol_Hold = ADSample_Info.INV_AC_Vol_AD - AD_Correct_Vref.out_Val;//减去偏置电压   
    ADSample_Info.INV_AC_Vol_AD_FIR = (ADSample_Info.INV_AC_Vol_AD_FIR * 1596 + ADSample_Info.INV_AC_Vol_Hold * 2500)>> 12;	

    

    //逆变电压滞后输入电压
    if( COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE && Run_Deal.flag.bit.OpenDriver_Ok == E_TRUE)
    //if( COM_Ctr_Info.INV_PFC_Mode_Select == PFC_MODE )
    { 
        if(ad_ad_cnt<600)
            ad_ad_cnt++;
        if(ad_ad_cnt>=600)
            ADSample_Info.PFC_AC_Vol_AD_FIR = ADSample_Info.INV_AC_Vol_AD_FIR;        
    }
    else
    {
        ad_ad_cnt = 0;
    }    
    
}


/*************************************************
Description: COM_AuxPowerSample
Input      : 
Return     : 
Others     : 辅助电源电压采样
*************************************************/
void COM_AuxPowerSample(void)
{	
    //ANI6 电源电压采样 获取ANI6通道值
    ADC->ADS = ADC_CHANNEL_6; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.auxPower_AD = ADC->ADCR;  // 读取12位A/D转换结果
    ADSample_Info.auxPower_AD_FIR = ADSample_Info.auxPower_AD;//( ADSample_Info.auxPower_AD_FIR * 96  + ( ADSample_Info.auxPower_AD ) * 4000 )>> 12;	

}


/*************************************************
Description: COM_TempNTC_Sample
Input      : 
Return     : 
Others     : NTC温度采样
*************************************************/
void COM_TempNTC_Sample(void)
{
    //ANI5 散热器温度采样
    ADC->ADS = ADC_CHANNEL_5; //指定模拟输入通道号
    ADC->ADM0 |= ADCS; //允许转换运行
    while((ADC->ADM0 & ADCS) != 0);  //等待AD中断标记为1
    ADSample_Info.temp_NTC_AD = ADC->ADCR;  // 读取12位A/D转换结果
    ADSample_Info.temp_NTC_AD_FIR = ADSample_Info.temp_NTC_AD;//( ADSample_Info.temp_NTC_AD_FIR * 96  + ( ADSample_Info.temp_NTC_AD ) * 4000 )>> 12;	
}


/*************************************************
Description: COM_Altern_Sample
Input      : 
Return     : 
Others     : 轮询采样温度和辅助电源
*************************************************/
void COM_Altern_Sample(void)
{
    static int8_t Altern_Cnt = 0;

    if(Altern_Cnt == 0 )
    {
        COM_TempNTC_Sample();//温度采样
        Altern_Cnt = 1;
    }
    else  if(Altern_Cnt == 1 )
    {
        COM_AuxPowerSample();//辅助电源电压采样   
        Altern_Cnt = 2;
    }  
    else 
    {
        COM_Vref_Sample();//VREF电压采样   
        Altern_Cnt = 0;
    }       
}

/*************************************************
Description: RMS_PQ_Calc
Input      : 
Return     : 使用定义法(均方根)计算输出电压有效值：先平方再求和后求平均值；最后开方
Others     : 没有进行开方运行是为了在满足性能与功能的基础上尽量减小时间开销
*************************************************/

int16_t P_table[680] = {0};
int16_t INV_AC_Vol_table[680] = {0};
int16_t PFC_AC_Vol_table[680] = {0};
int16_t CurLoad_table[680] = {0};
int16_t CurInduc_table[680] = {0};

int32_t sum_PFC_AC_Vol,sum_INV_AC_Vol = 0;
void RMS_PQ_Calc(RMS_PQ_Var_t *rms_PQ)
{
    //P值计算
    if(rms_PQ->INV_AC_Vol_Peak < 0)     rms_PQ->INV_AC_Vol_Peak     = -rms_PQ->INV_AC_Vol_Peak;
    if(rms_PQ->PFC_AC_Vol_Peak < 0)     rms_PQ->PFC_AC_Vol_Peak     = -rms_PQ->PFC_AC_Vol_Peak;
    if(rms_PQ->curLoad_Peak < 0)    rms_PQ->curLoad_Peak    = -rms_PQ->curLoad_Peak;
    if(rms_PQ->curInduc_Peak < 0)   rms_PQ->curInduc_Peak   = -rms_PQ->curInduc_Peak;    
    rms_PQ->sum_P = rms_PQ->sum_P - P_table[rms_PQ->periodDot_Cnt];   
    P_table[rms_PQ->periodDot_Cnt] = ((int32_t)rms_PQ->INV_AC_Vol_Peak * rms_PQ->curInduc_Peak)>>12;
    rms_PQ->sum_P = ((rms_PQ->sum_P + P_table[rms_PQ->periodDot_Cnt]));
  
    //INV_RMS_VOL值计算
    rms_PQ->sum_INV_AC_Vol = rms_PQ->sum_INV_AC_Vol - INV_AC_Vol_table[rms_PQ->periodDot_Cnt];   
    INV_AC_Vol_table[rms_PQ->periodDot_Cnt] = ((int32_t)rms_PQ->INV_AC_Vol_Peak * rms_PQ->INV_AC_Vol_Peak)>>12;
    rms_PQ->sum_INV_AC_Vol = ((rms_PQ->sum_INV_AC_Vol + INV_AC_Vol_table[rms_PQ->periodDot_Cnt]));
    rms_PQ->sum_INV_AC_Vol_Hold = rms_PQ->sum_INV_AC_Vol_Hold + INV_AC_Vol_table[rms_PQ->periodDot_Cnt];
    
    //PFC_RMS_VOL值计算
    rms_PQ->sum_PFC_AC_Vol = rms_PQ->sum_PFC_AC_Vol - PFC_AC_Vol_table[rms_PQ->periodDot_Cnt];   
    PFC_AC_Vol_table[rms_PQ->periodDot_Cnt] = ((int32_t)rms_PQ->PFC_AC_Vol_Peak * rms_PQ->PFC_AC_Vol_Peak)>>12;
    rms_PQ->sum_PFC_AC_Vol = ((rms_PQ->sum_PFC_AC_Vol + PFC_AC_Vol_table[rms_PQ->periodDot_Cnt]));
    rms_PQ->sum_PFC_AC_Vol_Hold = rms_PQ->sum_PFC_AC_Vol_Hold + PFC_AC_Vol_table[rms_PQ->periodDot_Cnt];
    
    //RMS_LoadCur值计算
    rms_PQ->sum_CurLoad = rms_PQ->sum_CurLoad - CurLoad_table[rms_PQ->periodDot_Cnt];   
    CurLoad_table[rms_PQ->periodDot_Cnt] = ((int32_t)rms_PQ->curLoad_Peak * rms_PQ->curLoad_Peak)>>12;
    rms_PQ->sum_CurLoad = ((rms_PQ->sum_CurLoad + CurLoad_table[rms_PQ->periodDot_Cnt]));     
  
    //RMS_InductorCur值计算
    rms_PQ->sum_CurInduc = rms_PQ->sum_CurInduc - CurInduc_table[rms_PQ->periodDot_Cnt];   
    CurInduc_table[rms_PQ->periodDot_Cnt] = ((int32_t)rms_PQ->curInduc_Peak * rms_PQ->curInduc_Peak)>>12;
    rms_PQ->sum_CurInduc = ((rms_PQ->sum_CurInduc + CurInduc_table[rms_PQ->periodDot_Cnt]));
   
   
    //计算有效值计数值
    rms_PQ->periodDot_Cnt++;
    if ( rms_PQ->periodDot_Cnt >= rms_PQ->periodDot_Val )
    {
        rms_PQ->periodDot_Cnt           = 0;	
        rms_PQ->sum_PFC_AC_Vol          = rms_PQ->sum_PFC_AC_Vol_Hold;
        rms_PQ->sum_INV_AC_Vol          = rms_PQ->sum_INV_AC_Vol_Hold;
        rms_PQ->sum_PFC_AC_Vol_Hold     = 0;
        rms_PQ->sum_INV_AC_Vol_Hold     = 0;
    }
    
}

/*************************************************
Description: RMS_PQ_Update
Input      : 
Return     : 
Others     : 有效值、功率数据处理
*************************************************/
void RMS_PQ_Update(RMS_PQ_Var_t *rms_PQ)
{
    int32_t     out_P_temp = 0;
    uint32_t    out_INV_Vol_temp = 0;
    uint32_t    out_PFC_Vol_temp = 0;
    uint32_t    out_LoadCur_temp = 0;
    uint32_t    out_InductorCur_temp = 0;

    //INV_RMS_VOL值计算
    out_INV_Vol_temp = (rms_PQ->sum_INV_AC_Vol * rms_PQ->dot_Reciprocal)>>15;
    rms_PQ->out_RMS_INV_AC_Vol_FIR = sqrt(out_INV_Vol_temp * (COM_AC_VOL_BASE * COM_AC_VOL_BASE)) ;  

    rms_PQ->out_RMS_INV_AC_Vol_FIR = rms_PQ->out_RMS_INV_AC_Vol_FIR>>4;
    rms_PQ->out_RMS_INV_AC_Vol_Hold = DFILTER(7,rms_PQ->out_RMS_INV_AC_Vol_FIR,rms_PQ->out_RMS_INV_AC_Vol_Hold);

    rms_PQ->out_RMS_INV_AC_Vol = rms_PQ->out_RMS_INV_AC_Vol_Hold >> 16;  //输出AC_VOL有效值需 >>2 

    
    //PFC_RMS_VOL值计算
    out_PFC_Vol_temp = (rms_PQ->sum_PFC_AC_Vol * rms_PQ->dot_Reciprocal)>>15;
    rms_PQ->out_RMS_PFC_AC_Vol_FIR = sqrt(out_PFC_Vol_temp * (COM_AC_VOL_BASE * COM_AC_VOL_BASE)) ;        
    rms_PQ->out_RMS_PFC_AC_Vol_FIR = rms_PQ->out_RMS_PFC_AC_Vol_FIR>>4;
    
    rms_PQ->out_RMS_PFC_AC_Vol_Hold = DFILTER(8,rms_PQ->out_RMS_PFC_AC_Vol_FIR,rms_PQ->out_RMS_PFC_AC_Vol_Hold);
    rms_PQ->out_RMS_PFC_AC_Vol = rms_PQ->out_RMS_PFC_AC_Vol_Hold >> 16;  //输出AC_VOL有效值需 >>2 
    
    
    //RMS_LoadCur值计算
    out_LoadCur_temp = (rms_PQ->sum_CurLoad * rms_PQ->dot_Reciprocal)>>9;  //15 - 9 = 6
    rms_PQ->out_RMS_CurLoad_FIR = sqrt(out_LoadCur_temp * (COM_CUR_LOAD_BASE * COM_CUR_LOAD_BASE)) ;   //6+12 = 18  
      
    rms_PQ->out_RMS_CurLoad_Hold = DFILTER(6,rms_PQ->out_RMS_CurLoad_FIR,rms_PQ->out_RMS_CurLoad_Hold);
    rms_PQ->out_RMS_CurLoad = rms_PQ->out_RMS_CurLoad_Hold >> 16;  //输出AC_LoadCur有效值需 >> 9   
  
    //RMS_InductorCur值计算
    out_InductorCur_temp = (rms_PQ->sum_CurInduc * rms_PQ->dot_Reciprocal)>>9;  //15 - 9 = 6
    rms_PQ->out_RMS_CurInduc_FIR = sqrt(out_InductorCur_temp * (COM_CUR_INDUC_BASE * COM_CUR_INDUC_BASE)) ;   //6+12 = 18  

    rms_PQ->out_RMS_CurInduc_Hold = DFILTER(6,rms_PQ->out_RMS_CurInduc_FIR,rms_PQ->out_RMS_CurInduc_Hold);
    rms_PQ->out_RMS_CurInduc = rms_PQ->out_RMS_CurInduc_Hold >> 16;  //输出AC_LoadCur有效值需 >> 9 
   
   
    //P值计算
    out_P_temp = rms_PQ->sum_P * rms_PQ->dot_Reciprocal>>15;
    rms_PQ->out_P_FIR =  out_P_temp * COM_AC_VOL_BASE * COM_CUR_INDUC_BASE >> 12 ;//有功功率真实值
    
    rms_PQ->out_P_Hold = DFILTER(7,rms_PQ->out_P_FIR,rms_PQ->out_P_Hold);
    rms_PQ->out_P = rms_PQ->out_P_Hold >> 16;	    
    
//    if(rms_PQ->out_P > 750)
//    rms_PQ->out_P = rms_PQ->out_P - 20;
    if(rms_PQ->out_P < 0)
    {
       rms_PQ->out_P = 0; 
    }

    //S值计算
    rms_PQ->out_S_FIR =  rms_PQ->out_RMS_CurLoad * rms_PQ->out_RMS_INV_AC_Vol >> 11;//视在功率真实值
    rms_PQ->out_S_Hold = DFILTER(4,rms_PQ->out_S_FIR,rms_PQ->out_S_Hold);
    rms_PQ->out_S = rms_PQ->out_S_Hold >> 16;    
    
    if(rms_PQ->out_S < 0)
    {
       rms_PQ->out_S = 0; 
    }    
}   
