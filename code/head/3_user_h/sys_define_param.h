
/*****************************************************************************
Copyright (C) 2021 China Micro Semiconductor Limited Company. All Rights Reserved.
@Description: 
@Author     : 
@Version    : 0.0.1  
@History    : 
@Attention  ：
*****************************************************************************/


#ifndef __SYS_DEFINE_PARAM_H
#define	__SYS_DEFINE_PARAM_H

/****************************************************************************/
/*	include files
*****************************************************************************/
#include "sys_define_config.h"
/****************************************************************************/
#define UART1_HEART_VAL                                 (500)//ms
#define UART1_SEND_PERIOD_VAL                           (2)
#define UART1_SEND_NUM                                  (16)//2字节帧头+12字节数据位+2字节校验位
#define UART1_RECE_NUM                                  (16)//2字节帧头+12字节数据位+2字节校验位


/***************************************************************************/
/*-------------------PQ下垂控制----------------------------------------*/
/***************************************************************************/
#define PI                                              (3.1415)//3.1415*4096
#define PERIOD_COEFF                                    (int32_t)(COM_MCU_CLK * 2 * PI)

#if ( INV_AC_VOL_FREQ_SELECT == INV_AC_VOL_FREQ_50HZ )
    #define OMIGA_REF                                   (int32_t)(2 * PI * INV_AC_VOL_FREQ_50HZ)//2*PI*f_base
#else
    #define OMIGA_REF                                   (int32_t)(2 * PI * INV_AC_VOL_FREQ_60HZ)//2*PI*f_base
#endif

/*------------------------------------------------------------------------------------*/
//输出频率限定：换算50HZ   = 20.0ms    20.0ms/52us = 384   50Hz
/*------------------------------------------------------------------------------------*/
#define	INV_FREQ_TIME_MAX                               (INV_PWM_FREQ/30)//45Hz
#define	INV_FREQ_TIME_UP_50HZ                           (INV_PWM_FREQ/47)//47Hz
#define	INV_FREQ_TIME_DN_50HZ                           (INV_PWM_FREQ/53)//53Hz
#define	INV_FREQ_TIME_UP_60HZ                           (INV_PWM_FREQ/57)//57Hz
#define	INV_FREQ_TIME_DN_60HZ                           (INV_PWM_FREQ/63)//63Hz
#define INV_JUDGE_VOL_RMS_VAL                           (40 << 2) //40V

/*------------------------------------------------------------------------------------*/
//虚拟阻抗值设定
/*------------------------------------------------------------------------------------*/
#define INV_VIRTUAL_RES                                 (1500)//
#define INV_VIRTUAL_RES_MIN                             (10)//

//降压启动：step-down start--SDS
//降压启动电流触发阈值
#define INV_SDS_I_ACOUT_P_VAL                           (int32_t)(30.0*4096/COM_CUR_INDUC_BASE)//短路电感电流瞬时值(peak)设定阈值 
//输出降压电压幅值系数设定
#define INV_SDS_AMP_REF_VAL                             (1000)//


//PFC直流母线电压阈值设定
#define PFC_VBUS_UpLIMIT_VAL			                ((495 << 12) / COM_VBUS_BASE)//PFC升压中超过该值关闭PWM      
#define PFC_VBUS_REF			                        (362L << 2 )//母线参考电压：403V   
#define PFC_VBUS_REF_INIT_SS			                ((PFC_VBUS_REF * 2 >>3) << 6)//母线参考电压缓启转换值-初始值

#define PFC_VBUS_REF_MAX			                    (485 << 2)//母线参考值上限：
#define PFC_VBUS_REF_MIN			                    (355 << 2)//母线参考值下限：

//PFC模式：发Ready_OK信号母线判定条件
#define PFC_VBUS_READY_OK_MAX			                ((380 << 12) / COM_VBUS_BASE)//母线判定上限：
#define PFC_VBUS_READY_OK_MIN			                ((300 << 12) / COM_VBUS_BASE)//母线判定下限：

//峰值：peak(P)
//PFC模式：市电故障判定条件
#define PFC_V_ACIN_P_UP_NOK			                    ((int32_t)((265 *1.414 * 4096) / COM_AC_VOL_BASE))//
#define PFC_V_ACIN_P_DN_NOK_4			                ((int32_t)((172 *1.414 * 4096) / COM_AC_VOL_BASE))
//PFC模式：市电接入判定条件
#define PFC_V_ACIN_P_UP_OK			                    ((int32_t)((257 *1.414 * 4096) / COM_AC_VOL_BASE))//
#define PFC_V_ACIN_P_DN_OK			                    ((int32_t)((180 *1.414 * 4096) / COM_AC_VOL_BASE))

//sin(2pi*(480/8/480))=0.707
#define PFC_V_ACIN_P_DN_NOK_8		                    ((int32_t)((75 *1.414 * 4096) / COM_AC_VOL_BASE))
//sin(2pi*(480/16/480))=0.38
#define PFC_V_ACIN_P_DN_NOK_16		                    ((int32_t)((45 *1.414 * 4096) / COM_AC_VOL_BASE))

//峰值：peak(P)
//电感电流峰值
#define COM_I_INDUC_P_UP			                    ((int32_t)((6 *1.414 * 4096) / COM_CUR_INDUC_BASE))//
#define COM_I_INDUC_P_DN			                    ((int32_t)((6 *1.414 * 4096) / COM_CUR_INDUC_BASE))

/*------------------------------------------------------------------------------------*/
//开机检测温度参数设置
/*------------------------------------------------------------------------------------*/
#define COM_START_CHECK_TEMP_UP_RES                     (2.240)//设定温度70℃对应NTC电阻值(KΩ)
#define COM_START_CHECK_TEMP_UP_BACK_RES                (1.678)//设定温度80℃对应NTC电阻值(KΩ)
#define COM_START_CHECK_TEMP_UP                         (int32_t)((COM_START_CHECK_TEMP_UP_RES/(COM_START_CHECK_TEMP_UP_RES+HW_TEMP_DIVIDE_RES)*4096))  
#define COM_START_CHECK_TEMP_UP_BACK                    (int32_t)((COM_START_CHECK_TEMP_UP_BACK_RES/(COM_START_CHECK_TEMP_UP_BACK_RES+HW_TEMP_DIVIDE_RES)*4096)) 
#define COM_START_CHECK_TEMP_UP_TIME		            (700)//延时时间(ms)


/*------------------------------------------------------------------------------------*/
//开机检测辅助电源参数设置
/*------------------------------------------------------------------------------------*/
#define COM_START_CHECK_AUX_POWER_UP                    (int32_t)((15.0 * 4096)/COM_AUX_POWER_BASE)//转换为与AD采样值统一单位进行比较   
#define COM_START_CHECK_AUX_POWER_UP_BACK               (int32_t)((16.0 * 4096)/COM_AUX_POWER_BASE)
#define COM_START_CHECK_AUX_POWER_UP_TIME		        (500)//延时时间(ms)

#define COM_START_CHECK_AUX_POWER_DN                    (int32_t)(( 9.0 * 4096)/COM_AUX_POWER_BASE)//转换为与AD采样值统一单位进行比较	
#define COM_START_CHECK_AUX_POWER_DN_BACK               (int32_t)(( 8.0 * 4096)/COM_AUX_POWER_BASE)
#define COM_START_CHECK_AUX_POWER_DN_TIME			    (500)//延时时间(ms)

/*------------------------------------------------------------------------------------*/
//开机检测输入电压参数设置
/*------------------------------------------------------------------------------------*/
#define PFC_START_CHECK_AC_VOL_UP                       (257L << 2 )
#define PFC_START_CHECK_AC_VOL_UP_BACK                  (263L << 2 )
#define PFC_START_CHECK_AC_VOL_UP_TIME			        (100)

#define PFC_START_CHECK_AC_VOL_DN                       (180L << 2 )
#define PFC_START_CHECK_AC_VOL_DN_BACK                  (174L << 2 )
#define PFC_START_CHECK_AC_VOL_DN_TIME			        (100)

/*------------------------------------------------------------------------------------*/
//开机检测输入电压频率参数设置
/*------------------------------------------------------------------------------------*/
#define PFC_START_CHECK_FREQ_UP                         (PFC_PWM_FREQ/45)//45HZ
#define PFC_START_CHECK_FREQ_UP_BACK                    (PFC_PWM_FREQ/44)
#define PFC_START_CHECK_FREQ_UP_TIME			        (100)

#define PFC_START_CHECK_FREQ_DN                         (INV_PWM_FREQ/65)//65HZ
#define PFC_START_CHECK_FREQ_DN_BACK                    (INV_PWM_FREQ/66)
#define PFC_START_CHECK_FREQ_DN_TIME			        (100)



#if ( INV_AC_VOL_OUT_SELECT == INV_AC_VOL_OUT_120 )			 		
    /*------------------------------------------------------------------------------------*/
    //开机检测母线参数设置
    /*------------------------------------------------------------------------------------*/
    #define INV_START_CHECK_VBUS_UP                     (( 215 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较  
    #define INV_START_CHECK_VBUS_UP_BACK                (( 220 << 12 ) / COM_VBUS_BASE )
    #define INV_START_CHECK_VBUS_UP_TIME		        (500)//延时时间(ms)

    #define INV_START_CHECK_VBUS_DN                     (( 140 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较	
    #define INV_START_CHECK_VBUS_DN_BACK                (( 135 << 12 ) / COM_VBUS_BASE )
    #define INV_START_CHECK_VBUS_DN_TIME		        (500)//延时时间(ms)

    /*------------------------------------------------------------------------------------*/
    //母线过压参数设置
    /*------------------------------------------------------------------------------------*/
    #define COM_VBUS_OVP1_TIME		                    (80)//延时时间(ms)
    #define COM_VBUS_OVP2_TIME			                (40)//延时时间(ms))
    #define COM_VBUS_OVP3_TIME			                (10)//延时时间(ms)

    #define COM_VBUS_OVP1_VAL			                (( 240 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define COM_VBUS_OVP2_VAL			                (( 245 << 12 ) / COM_VBUS_BASE )
    #define COM_VBUS_OVP3_VAL			                (( 250 << 12 ) / COM_VBUS_BASE )

    #define COM_VBUS_OVP1_VAL_BACK                      (( 235 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define COM_VBUS_OVP2_VAL_BACK			            (( 240 << 12 ) / COM_VBUS_BASE )
    #define COM_VBUS_OVP3_VAL_BACK			            (( 245 << 12 ) / COM_VBUS_BASE )
    /*------------------------------------------------------------------------------------*/
    //母线欠压参数设置
    /*------------------------------------------------------------------------------------*/
    #define INV_VBUS_LVP1_TIME			                (5000)//延时时间(ms)
    #define INV_VBUS_LVP2_TIME			                (1000)//延时时间(ms)
    #define INV_VBUS_LVP3_TIME			                (10)//延时时间(ms)

    #define INV_VBUS_LVP1_VAL			                (( 150 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define INV_VBUS_LVP2_VAL			                (( 140 << 12 ) / COM_VBUS_BASE )
    #define INV_VBUS_LVP3_VAL		                    (( 130 << 12 ) / COM_VBUS_BASE )

    #define INV_VBUS_LVP1_VAL_BACK                      (( 155 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define INV_VBUS_LVP2_VAL_BACK			            (( 145 << 12 ) / COM_VBUS_BASE )
    #define INV_VBUS_LVP3_VAL_BACK			            (( 135 << 12 ) / COM_VBUS_BASE )


    /***************************************************************************/
    //输出过压/欠压参数设置
    /***************************************************************************/
    #define INV_ACOUT_OVP_TIME                          (300)//延时时间(ms)        
    #define INV_ACOUT_OVP_VAL                           (135 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较  
    #define INV_ACOUT_OVP_VAL_BACK                      (130 << 2)  

    #define INV_ACOUT_LVP_TIME                          (500)//延时时间(ms) 
    #define INV_ACOUT_LVP_VAL                           (100 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较 
    #define INV_ACOUT_LVP_VAL_BACK                      (105 << 2)      

#else
    /*------------------------------------------------------------------------------------*/
    //开机检测母线参数设置
    /*------------------------------------------------------------------------------------*/
    #define INV_START_CHECK_VBUS_UP                     (( 490 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较  
    #define INV_START_CHECK_VBUS_UP_BACK                (( 485 << 12 ) / COM_VBUS_BASE )
    #define INV_START_CHECK_VBUS_UP_TIME		        (10)//延时时间(ms)

    #define INV_START_CHECK_VBUS_DN                     (( 310 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较	
    #define INV_START_CHECK_VBUS_DN_BACK                (( 305 << 12 ) / COM_VBUS_BASE )
    #define INV_START_CHECK_VBUS_DN_TIME			    (10)//延时时间(ms)

    /*------------------------------------------------------------------------------------*/
    //母线过压参数设置
    /*------------------------------------------------------------------------------------*/
    #define COM_VBUS_OVP1_TIME		                    (300)//延时时间(ms)
    #define COM_VBUS_OVP2_TIME			                (300)//延时时间(ms))
    #define COM_VBUS_OVP3_TIME			                (300)//延时时间(ms)

    #define COM_VBUS_OVP1_VAL			                (( 498 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define COM_VBUS_OVP2_VAL			                (( 498 << 12 ) / COM_VBUS_BASE )
    #define COM_VBUS_OVP3_VAL			                (( 498 << 12 ) / COM_VBUS_BASE )

    #define COM_VBUS_OVP1_VAL_BACK                      (( 435 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define COM_VBUS_OVP2_VAL_BACK			            (( 440 << 12 ) / COM_VBUS_BASE )
    #define COM_VBUS_OVP3_VAL_BACK			            (( 445 << 12 ) / COM_VBUS_BASE )
    /*------------------------------------------------------------------------------------*/
    //母线欠压参数设置
    /*------------------------------------------------------------------------------------*/
    #define INV_VBUS_LVP1_TIME			                (2000)//延时时间(ms)
    #define INV_VBUS_LVP2_TIME			                (1000)//延时时间(ms)
    #define INV_VBUS_LVP3_TIME			                (10)//延时时间(ms)

    #define INV_VBUS_LVP1_VAL			                (( 285 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define INV_VBUS_LVP2_VAL			                (( 280 << 12 ) / COM_VBUS_BASE )
    #define INV_VBUS_LVP3_VAL		                    (( 275 << 12 ) / COM_VBUS_BASE )

    #define INV_VBUS_LVP1_VAL_BACK                      (( 290 << 12 ) / COM_VBUS_BASE )//转换为与AD采样值统一单位进行比较
    #define INV_VBUS_LVP2_VAL_BACK			            (( 285 << 12 ) / COM_VBUS_BASE )
    #define INV_VBUS_LVP3_VAL_BACK			            (( 280 << 12 ) / COM_VBUS_BASE )


    /***************************************************************************/
    //输出过压/欠压参数设置
    /***************************************************************************/
    #define INV_ACOUT_OVP_TIME                          (300)//延时时间(ms)        
    #define INV_ACOUT_OVP_VAL                           (255 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较  
    #define INV_ACOUT_OVP_VAL_BACK                      (245 << 2)  

    #define INV_ACOUT_LVP_TIME                          (1500)//延时时间(ms) 
    #define INV_ACOUT_LVP_VAL                           (50 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较 
    #define INV_ACOUT_LVP_VAL_BACK                      (165 << 2)      
    
#endif	

/***************************************************************************/
//输出短路变量设置
//短路保护：SCP(short circuit protect)
/***************************************************************************/
#define INV_V_ACOUT_SCP_TIME                            (25)//延时时间(ms)      	
#define INV_V_ACOUT_SCP_VAL                             (20 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较 
#define INV_V_ACOUT_SCP_VAL_BACK                        (55 << 2)  

#define INV_V_ACOUT_P_SCP_TIME                          (25)//延时时间(ms)      	
#define INV_V_ACOUT_P_SCP_VAL                           (20.0*1.414*4096/COM_AC_VOL_BASE)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较 
#define INV_V_ACOUT_P_SCP_VAL_BACK                      (50.0*1.414*4096/COM_AC_VOL_BASE)//输出电压瞬时值(peak)设定阈值   


#define INV_I_ACOUT_P_SCP_VAL                           (30.0*4096/COM_CUR_INDUC_BASE)//短路电感电流瞬时值(peak)设定阈值 



//启用短路功能相关设定值
#define INV_ACOUT_SCP_START_FLAG                        (1)//1：初始态不启用短路功能；0：初始态启用短路功能
#define INV_ACOUT_SCP_START_TIME                        (100)//延时时间(ms)  
#define INV_ACOUT_SCP_START_VAL                         (100 << 2)//计算出的有效值(>>2)变为真实有效值，所以在设定电压值上(<<2)进行比较 


/*------------------------------------------------------------------------------------*/
//PFC过载P(W)参数设置
/*------------------------------------------------------------------------------------*/
#define PFC_P_OLP1_TIME                                 (10000)//(ms)
#define PFC_P_OLP2_TIME                                 (2000)//(ms)
#define PFC_P_OLP1_VAL                                  (1400)  //功率保护设定值 (W)
#define PFC_P_OLP2_VAL                                  (1550)
#define PFC_P_OLP1_VAL_BACK                             (1900)
#define PFC_P_OLP2_VAL_BACK                             (1900)

/*------------------------------------------------------------------------------------*/
//PFC过流参数设置
/*------------------------------------------------------------------------------------*/
#define PFC_RMS_OCP1_TIME                               (3000)     //(ms) 
#define PFC_RMS_OCP2_TIME                               (1000)     //(ms) 
#define PFC_RMS_OCP1_VAL                                (10 << 9)   //实际电流：10A * 512
#define PFC_RMS_OCP2_VAL                                (10 << 9)   //实际电流：10A * 512
#define PFC_RMS_OCP1_VAL_BACK                           (6 << 9)   //实际电流：8A * 512
#define PFC_RMS_OCP2_VAL_BACK                           (6 << 9)   //实际电流：8A * 512  



/*------------------------------------------------------------------------------------*/
//INV-有功功率P(W)过载参数设置
/*------------------------------------------------------------------------------------*/
#define INV_P_OLP1_TIME                                 (120000)//延时时间(ms)   
#define INV_P_OLP2_TIME                                 (20000)//延时时间(ms)    
#define INV_P_OLP3_TIME	                                (2000)//延时时间(ms)     
#define INV_P_OLP4_TIME	                                (1000)//延时时间(ms)     

#define INV_P_OLP1_VAL                                  (2200)//设定功率值(W)      
#define INV_P_OLP2_VAL                                  (2400)      
#define INV_P_OLP3_VAL	                                (2800)      
#define INV_P_OLP4_VAL	                                (3600) 

#define INV_P_OLP1_VAL_BACK                             (1940)//设定功率值(W)
#define INV_P_OLP2_VAL_BACK                             (2340)
#define INV_P_OLP3_VAL_BACK	                            (2740)
#define INV_P_OLP4_VAL_BACK	                            (3540)


/*------------------------------------------------------------------------------------*/
//视在功率-S(VA)过载参数设置
/*------------------------------------------------------------------------------------*/
#define INV_S_OLP1_TIME                                 (120000)//延时时间(ms)   
#define INV_S_OLP2_TIME                                 (20000)//延时时间(ms)    
#define INV_S_OLP3_TIME	                                (2000)//延时时间(ms)     
#define INV_S_OLP4_TIME	                                (1000)//延时时间(ms)     

#define INV_S_OLP1_VAL                                  (2500)//设定功率值(VA)      
#define INV_S_OLP2_VAL                                  (2700)      
#define INV_S_OLP3_VAL	                                (3100)      
#define INV_S_OLP4_VAL	                                (3900) 

#define INV_S_OLP1_VAL_BACK                             (2440)//设定功率值(VA)
#define INV_S_OLP2_VAL_BACK                             (2640)
#define INV_S_OLP3_VAL_BACK	                            (3040)
#define INV_S_OLP4_VAL_BACK	                            (3840)




 /***************************************************************************/
//辅助电源过压/欠压设置
/***************************************************************************/
#define COM_AUX_POWER_OVP_TIME                          (100)//保时时间(ms))
#define COM_AUX_POWER_OVP_VAL                           (int32_t)((16.0 * 4096)/COM_AUX_POWER_BASE)//转换为与AD采样值统一单位进行比较   
#define COM_AUX_POWER_OVP_VAL_BACK                      (int32_t)((15.0 * 4096)/COM_AUX_POWER_BASE)   

#define COM_AUX_POWER_LVP_TIME                          (100)//延时时间(ms) 
#define COM_AUX_POWER_LVP_VAL                           (int32_t)((8.5 * 4096)/COM_AUX_POWER_BASE)//转换为与AD采样值统一单位进行比较    
#define COM_AUX_POWER_LVP_VAL_BACK                      (int32_t)((9.0 * 4096)/COM_AUX_POWER_BASE)


/***************************************************************************/
//过温设置
/***************************************************************************/	
#define COM_OTP1_TIME                                   (500)//延时时间(ms)
#define COM_OTP2_TIME                                   (500)//延时时间(ms)
#define COM_OTP1_RES                                    (1.678)//设定温度80℃对应NTC电阻值(KΩ)
#define COM_OTP2_RES                                    (1.275)//设定温度90℃对应NTC电阻值(KΩ)
#define COM_OTP1_BACK_RES                               (2.240)//设定温度70℃对应NTC电阻值(KΩ)
#define COM_OTP2_BACK_RES                               (2.240)//设定温度70℃对应NTC电阻值(KΩ)                          
#define COM_OTP1_VAL                                    (int32_t)((COM_OTP1_RES/(COM_OTP1_RES+HW_TEMP_DIVIDE_RES)*4096))
#define COM_OTP2_VAL                                    (int32_t)((COM_OTP2_RES/(COM_OTP2_RES+HW_TEMP_DIVIDE_RES)*4096))
#define COM_OTP1_VAL_BACK                               (int32_t)((COM_OTP1_BACK_RES/(COM_OTP1_BACK_RES+HW_TEMP_DIVIDE_RES)*4096))
#define COM_OTP2_VAL_BACK                               (int32_t)((COM_OTP2_BACK_RES/(COM_OTP2_BACK_RES+HW_TEMP_DIVIDE_RES)*4096))	
/***************************************************************************/
/***************************************************************************/


/***************************************************************************/
//VREF参考电压保护点设置
/***************************************************************************/	
#define COM_VREF_OVP_TIME                               (500)//延时时间(ms)
#define COM_VREF_OVP_VAL                                (2148)//
#define COM_VREF_OVP_VAL_BACK                           (2070)

#define COM_VREF_LVP_TIME                               (500)//延时时间(ms)
#define COM_VREF_LVP_VAL                                (1948)//
#define COM_VREF_LVP_VAL_BACK                           (2020)	
/***************************************************************************/
/***************************************************************************/

/*------------------------------------------------------------------------------------*/
//INV负载过流参数有效值保护设置
//有效值：RMS
//过流保护：OCP
/*------------------------------------------------------------------------------------*/
#define INV_RMS_OCP1_TIME                               (2000)//延时时间(ms)
#define INV_RMS_OCP2_TIME                               (2000)//延时时间(ms)
#define INV_RMS_OCP3_TIME                               (2000)//延时时间(ms)
#define INV_RMS_OCP4_TIME                               (2000)//延时时间(ms)

#define INV_RMS_OCP1_VAL                                (int32_t)(19.0 * 512)//计算出的有效值(>>8)变为真实有效值，所以在设定电流值上(<<8)进行比较
#define INV_RMS_OCP2_VAL                                (int32_t)(19.0 * 512)   
#define INV_RMS_OCP3_VAL                                (int32_t)(19.0 * 512)//计算出的有效值(>>8)变为真实有效值，所以在设定电流值上(<<8)进行比较
#define INV_RMS_OCP4_VAL                                (int32_t)(19.0 * 512)   

#define INV_RMS_OCP1_VAL_BACK                           (int32_t)(18.6 * 512)//计算出的有效值(>>8)变为真实有效值，所以在设定电流值上(<<8)进行比较
#define INV_RMS_OCP2_VAL_BACK                           (int32_t)(18.6 * 512)  
#define INV_RMS_OCP3_VAL_BACK                           (int32_t)(18.6 * 512)//计算出的有效值(>>8)变为真实有效值，所以在设定电流值上(<<8)进行比较
#define INV_RMS_OCP4_VAL_BACK                           (int32_t)(18.6 * 512)  




/***************************************************************************/
//按键定义设置
/***************************************************************************/ 
#define COM_KEY_FREQ_CHOOSE_ACTIVE_LEVEL                (0)//有效电平设置0或者1
#define COM_KEY_FREQ_CHOOSE_C_DELAY_VAL                 (200)//按下消抖延时时间(ms)
#define COM_KEY_FREQ_CHOOSE_R_DELAY_VAL                 (100)//松开消抖延时时间(ms)

#define COM_KEY_INV_ON_ACTIVE_LEVEL                     (0)//有效电平设置0或者1
#define COM_KEY_INV_ON_C_DELAY_VAL                      (250)//按下消抖延时时间(ms)
#define COM_KEY_INV_ON_R_DELAY_VAL                      (100)//松开消抖延时时间(ms)
/*-------------------延时时间设定值-----------------------------------*/
#define COM_INV_ON_DELAY_TIME                           (500)//ms

//--------------------------------------------------------------------
//--------------------------------------------------------------------
//--------------------------------------------------------------------
/*VREF_AD校正值*/
//--------------------------------------------------------------------
#define COM_VREF_AD_CORRECT_UP                          (3100)
#define COM_VREF_AD_CORRECT_MID                         (2048)
#define COM_VREF_AD_CORRECT_DN                          (1000)
//--------------------------------------------------------------------

/*INV电压开机AD校正值*/
//--------------------------------------------------------------------
#define COM_V_ACOUT_AD_CORRECT_UP                       (2148)
#define COM_V_ACOUT_AD_CORRECT_MID                      (2048)
#define COM_V_ACOUT_AD_CORRECT_DN                       (1948)
//--------------------------------------------------------------------
/*PFC电压开机AD校正值*/
//--------------------------------------------------------------------
#define COM_V_ACIN_AD_CORRECT_UP                        (2200)
#define COM_V_ACIN_AD_CORRECT_MID                       (2048)
#define COM_V_ACIN_AD_CORRECT_DN                        (1800)
//--------------------------------------------------------------------
/*电感电流开机AD校正值*/
//--------------------------------------------------------------------
#define COM_I_INDUC_AD_CORRECT_UP                       (2200)
#define COM_I_INDUC_AD_CORRECT_MID                      (2048)
#define COM_I_INDUC_AD_CORRECT_DN                       (1800)
//--------------------------------------------------------------------
/*负载电流开机AD校正值*/
//--------------------------------------------------------------------
#define COM_I_LOAD_AD_CORRECT_UP                        (2200)
#define COM_I_LOAD_AD_CORRECT_MID                       (2048)
#define COM_I_LOAD_AD_CORRECT_DN                        (1800)
//--------------------------------------------------------------------

        


/***************************************************************************/
/***************************************************************************/
/*-------------------正弦表点数设置----------------------------------------*/
/***************************************************************************/
#if(INV_PWM_FREQ == 9600)
    #define SPWMWAVE_DOT_50Hz                           (192)                   
    #define SPWMWAVE_DOT_50Hz_2                         (96)                  
    #define SPWMWAVE_DOT_50Hz_4                         (48)                  
    #define SPWMWAVE_DOT_RECIPROCAL_50Hz                (171)//_IQ(1/192) * 32768
    #define SINE_FREQ_VALUE_50Hz                        (50)

    #define SPWMWAVE_DOT_60Hz                           (160)
    #define SPWMWAVE_DOT_60Hz_2                         (80)
    #define SPWMWAVE_DOT_60Hz_4                         (40)
    #define SPWMWAVE_DOT_RECIPROCAL_60Hz                (205)//_IQ(1/160*32768)  9.6K
    #define SINE_FREQ_VALUE_60Hz                        (60)//hz
#elif(INV_PWM_FREQ == 12000)
    #define SPWMWAVE_DOT_50Hz                           (240)                   
    #define SPWMWAVE_DOT_50Hz_2                         (120)                  
    #define SPWMWAVE_DOT_50Hz_4                         (60)                  
    #define SPWMWAVE_DOT_RECIPROCAL_50Hz                (137)//_IQ(1/240) * 32768
    #define SINE_FREQ_VALUE_50Hz                        (50)  
    

    #define SPWMWAVE_DOT_60Hz                           (200)
    #define SPWMWAVE_DOT_60Hz_2                         (100)
    #define SPWMWAVE_DOT_60Hz_4                         (50)
    #define SPWMWAVE_DOT_RECIPROCAL_60Hz                (164)//_IQ(1/320)  12K
    #define SINE_FREQ_VALUE_60Hz                        (60)//hz
#elif(INV_PWM_FREQ == 19200)
    #define SPWMWAVE_DOT_50Hz                           (384)              
    #define SPWMWAVE_DOT_50Hz_2                         (192)               
    #define SPWMWAVE_DOT_50Hz_4                         (96)              
    #define SPWMWAVE_DOT_RECIPROCAL_50Hz                (85)//_IQ(1/192) * 32768
    #define SINE_FREQ_VALUE_50Hz                        (50)//hz

    #define SPWMWAVE_DOT_60Hz                           (320)
    #define SPWMWAVE_DOT_60Hz_2                         (160)
    #define SPWMWAVE_DOT_60Hz_4                         (80)
    #define SPWMWAVE_DOT_RECIPROCAL_60Hz                (102)//_IQ(1/320*32768)
    #define SINE_FREQ_VALUE_60Hz                        (60)//hz
    
#elif(INV_PWM_FREQ == 20000)    
    #define SPWMWAVE_DOT_50Hz                           (480)              
    #define SPWMWAVE_DOT_50Hz_2                         (240)               
    #define SPWMWAVE_DOT_50Hz_4                         (120)              
    #define SPWMWAVE_DOT_RECIPROCAL_50Hz                (68)               
    #define SINE_FREQ_VALUE_50Hz                        (50)                
#elif(INV_PWM_FREQ == 24000)    
    #define SPWMWAVE_DOT_50Hz                           (480)              
    #define SPWMWAVE_DOT_50Hz_2                         (240)               
    #define SPWMWAVE_DOT_50Hz_4                         (120)              
    #define SPWMWAVE_DOT_RECIPROCAL_50Hz                (68)//_IQ(1/480) * 32768  24Khz
    #define SINE_FREQ_VALUE_50Hz                        (50)   
    
    #define SPWMWAVE_DOT_60Hz                           (400)
    #define SPWMWAVE_DOT_60Hz_2                         (200)
    #define SPWMWAVE_DOT_60Hz_4                         (100)
    #define SPWMWAVE_DOT_RECIPROCAL_60Hz                (82)//_IQ(1/400) * 32768  24K
    #define SINE_FREQ_VALUE_60Hz                        (60)//hz    
#endif


//--------------------------------------------------------------------
/*有效值计算参数设置*/
//--------------------------------------------------------------------
#define COM_RMS_DOT_VAL                                 (642)//点数值
#define COM_RMS_DOT_RECIPROCAL                          (32768/COM_RMS_DOT_VAL)//分度值 32768/642 = 51
//--------------------------------------------------------------------


#endif 

