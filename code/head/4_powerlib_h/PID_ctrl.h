/*****************************************************************************
Copyright (C) 2021 China Micro Semiconductor Limited Company. All Rights Reserved.
@Description: 
@Author     : 
@Version    : 0.0.1  
@History    : 
@Attention  ：
*****************************************************************************/

#ifndef __PID_CTRL_H
#define __PID_CTRL_H

#include "stdint.h"
#include "sys_define_config.h"

/*-------------------INV电压环参数---------------------------------------*/
#if INV_PID_LOOP_MODE  ==   INV_DOUBLE_LOOP //电压电流双环输出 
//    // 重复控制
    #define  INV_VOL_KP                                 (3000)
    #define  INV_VOL_KI                                 (3500)//双环参数
    // NO 重复控制
//    #define  INV_VOL_KP                                 (7300)
//    #define  INV_VOL_KI                                 (7300)//双环参数    
    #define  INV_VOL_OUT_MAX                            (32767)    
    #define  INV_VOL_OUT_MIN                            (-32767)

#else
//    #define  INV_VOL_KP                                 (1000)//单环参数 2000
//    #define  INV_VOL_KI                                 (400)//单环参数  400
    #define  INV_VOL_KP                                 (3000)//单环参数 2000
    #define  INV_VOL_KI                                 (3000)//单环参数  400
    
    #define  INV_VOL_OUT_MAX                            (4000)  
    #define  INV_VOL_OUT_MIN                            (-4000)
#endif
#define     INV_VOL_KD                                  (0)
#define     INV_VOL_ERR_MAX						        (29900)
#define     INV_VOL_ERR_MIN							    (-29900)
#define     INV_VOL_ERR_INTEGRAL_MAX                    (755350)    
#define     INV_VOL_ERR_INTEGRAL_MIN                    (-755350)
#define     INV_VOL_PERIOD_VALUE                        (0)


/*-------------------INV电流环参数---------------------------------------*/
#define     INV_CUR_KP                                  (5500)
#define     INV_CUR_KI                                  (00)
#define     INV_CUR_KD                                  (0)
#define     INV_CUR_ERR_MAX							    (32767)
#define     INV_CUR_ERR_MIN							    (-32767)
#define     INV_CUR_ERR_INTEGRAL_MAX                    (953500)    
#define     INV_CUR_ERR_INTEGRAL_MIN                    (-953500)
#define     INV_CUR_OUT_MAX                             (4000)    
#define     INV_CUR_OUT_MIN                             (-4000)
#define     INV_CUR_PERIOD_VALUE                        (0)


/*-------------------DCIM参数------------------------------------------*/
#define     INV_DCIM_KP                                 (20900)//(19900)
#define     INV_DCIM_KI                                 (1500)//(1500)
#define     INV_DCIM_KD                                 (0)
#define     INV_DCIM_ERR_MAX				            (32767)
#define     INV_DCIM_ERR_MIN						    (-32767)
#define     INV_DCIM_ERR_INTEGRAL_MAX                    (5350)    
#define     INV_DCIM_ERR_INTEGRAL_MIN                    (-5350)
#define     INV_DCIM_OUT_MAX                             (700)    
#define     INV_DCIM_OUT_MIN                             (-700)
#define     INV_DCIM_PERIOD_VALUE                        (0)


/*-------------------INV功率环参数---------------------------------------*/
#define     INV_POWER_REF                               (1020)//(W)
#define     INV_POWER_KP                                (4000)
#define     INV_POWER_KI                                (4000)
#define     INV_POWER_KD                                (0)
#define     INV_POWER_ERR_MAX						    (400)
#define     INV_POWER_ERR_MIN						    (-400)
#define     INV_POWER_ERR_INTEGRAL_MAX                  (150)    
#define     INV_POWER_ERR_INTEGRAL_MIN                  (-4550)
#define     INV_POWER_OUT_MAX                           (0)    
#define     INV_POWER_OUT_MIN                           (-700)
#define     INV_POWER_PERIOD_VALUE                      (10)



/*-------------------PFC电压环参数---------------------------------------*/
//PFC电压环参数
#define     PFC_VOL_KP                                  (1400)
#define     PFC_VOL_KI                                  (230)
#define     PFC_VOL_KD                                  (0)
#define     PFC_VOL_ERR_MAX						        (5000)
#define     PFC_VOL_ERR_MIN							    (-5000)
#define     PFC_VOL_ERR_INTEGRAL_MAX                    (31550)    
#define     PFC_VOL_ERR_INTEGRAL_MIN                    (-31550)//可限制空载母线电压振荡
#define     PFC_VOL_OUT_MAX                             (4096)    
#define     PFC_VOL_OUT_MIN                             (-8096)
#define     PFC_VOL_PERIOD_VALUE                        (12)//19.2KHz
//#define     PFC_VOL_PERIOD_VALUE                        (15)//24KHz


/*-------------------PFC电流环参数--------------------------------------*/
//PFC电流环参数
////#define     PFC_CUR_KP                                  (14900)//(44900)
////#define     PFC_CUR_KI                                  (1100)//(2500)

#define     PFC_CUR_KP                                  (11900)//(44900)
#define     PFC_CUR_KI                                  (1100)//(2500)

#define     PFC_CUR_KD                                  (0)
#define     PFC_CUR_ERR_MAX							    (4096)
#define     PFC_CUR_ERR_MIN						        (-4096)
#define     PFC_CUR_ERR_INTEGRAL_MAX                    (86550)    
#define     PFC_CUR_ERR_INTEGRAL_MIN                    (0)
#define     PFC_CUR_OUT_MAX                             (4090)    
#define     PFC_CUR_OUT_MIN                             (-4090)
#define     PFC_CUR_PERIOD_VALUE                        (0)



/*------------------------------------------------------------------------------*/
/*------------------------------------------------------------------------------*/
typedef struct { 
                    int32_t  ref;                  // 输入: 给定输入
                    int16_t  fdb;                  // 输入: 反馈输入
                    int32_t  err;                  // 变量: 当前误差
                    int32_t  err_n;                // 变量: 上次误差
                    int32_t  err_n2;  					   // 变量: 上上次误差
                    int32_t  err_Integral;				 // 变量: 积分累计误差	
                    int32_t  kp;                   // 参数: 比例系数          
                    int32_t  ki;                   // 参数: 积分系数        
                    int32_t  kd; 	                 // 参数: 微分系数
                    int32_t  err_Max;              // 参数: 当前误差上限幅          
                    int32_t  err_Min;              // 参数: 当前误差下限幅 
                    int32_t  err_Integral_Max;           // 参数: 积分输出上限幅
                    int32_t  err_Integral_Min;           // 参数: 积分输出下限幅
                    int32_t  out_Max;          // 参数: PID输出上限幅          
                    int32_t  out_Min;     	   // 参数: PID输出下限幅 
                    int32_t  up;                   // 变量: 比例输出
                    int32_t  ui;                   // 变量: 积分输出	
                    int32_t  ud;                   // 变量: 积分输出		
                    int32_t  out;                  // 变量: PID输出             
                    uint16_t  ctrl_Period_Cnt;
                    uint16_t  ctrl_Period_Val;    // 参数: 控制周期   
                   void  (*Calc)();	/* Pointer to calculation function */                          
			   } PID_Ctrl_Var_t;

              
/*-----------------------------------------------------------------------------
Default initalizer for the PARK object.
-----------------------------------------------------------------------------*/
#define INV_VOL_LOOP_DEFAULTS { 0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_VOL_KP,                     \
                                INV_VOL_KI,                     \
                                INV_VOL_KD,                     \
                                INV_VOL_ERR_MAX,                \
                                INV_VOL_ERR_MIN,                \
                                INV_VOL_ERR_INTEGRAL_MAX,       \
                                INV_VOL_ERR_INTEGRAL_MIN,       \
                                INV_VOL_OUT_MAX,                \
                                INV_VOL_OUT_MIN,                \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_VOL_PERIOD_VALUE,           \
                                (void (*)( unsigned int ))PID_Ctrl}

						
                                                             
#define INV_CUR_LOOP_DEFAULTS { 0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_CUR_KP,                     \
                                INV_CUR_KI,                     \
                                INV_CUR_KD,                     \
                                INV_CUR_ERR_MAX,                \
                                INV_CUR_ERR_MIN,                \
                                INV_CUR_ERR_INTEGRAL_MAX,       \
                                INV_CUR_ERR_INTEGRAL_MIN,       \
                                INV_CUR_OUT_MAX,                \
                                INV_CUR_OUT_MIN,                \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_CUR_PERIOD_VALUE,           \
                                (void (*)( unsigned int ))PID_Ctrl}
                              
#define INV_DCIM_LOOP_DEFAULTS { 0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_DCIM_KP,                     \
                                INV_DCIM_KI,                     \
                                INV_DCIM_KD,                     \
                                INV_DCIM_ERR_MAX,                \
                                INV_DCIM_ERR_MIN,                \
                                INV_DCIM_ERR_INTEGRAL_MAX,       \
                                INV_DCIM_ERR_INTEGRAL_MIN,       \
                                INV_DCIM_OUT_MAX,                \
                                INV_DCIM_OUT_MIN,                \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_DCIM_PERIOD_VALUE,           \
                                (void (*)( unsigned int ))PID_Ctrl}

#define INV_POWER_LOOP_DEFAULTS {INV_POWER_REF,                 \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_POWER_KP,                   \
                                INV_POWER_KI,                   \
                                INV_POWER_KD,                   \
                                INV_POWER_ERR_MAX,              \
                                INV_POWER_ERR_MIN,              \
                                INV_POWER_ERR_INTEGRAL_MAX,     \
                                INV_POWER_ERR_INTEGRAL_MIN,     \
                                INV_POWER_OUT_MAX,              \
                                INV_POWER_OUT_MIN,              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                0,                              \
                                INV_POWER_PERIOD_VALUE,         \
                                (void (*)( unsigned int ))PID_Ctrl}
                                                                

#define PFC_VOL_LOOP_DEFAULTS {0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                PFC_VOL_KP,         \
                                PFC_VOL_KI,         \
                                PFC_VOL_KD,         \
                                PFC_VOL_ERR_MAX,     \
                                PFC_VOL_ERR_MIN,     \
                                PFC_VOL_ERR_INTEGRAL_MAX,  \
                                PFC_VOL_ERR_INTEGRAL_MIN,  \
                                PFC_VOL_OUT_MAX,     \
                                PFC_VOL_OUT_MIN,     \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                PFC_VOL_PERIOD_VALUE,    \
                                (void (*)( unsigned int ))PFC_PID_Ctrl}

															
#define PFC_CUR_LOOP_DEFAULTS {0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                PFC_CUR_KP,         \
                                PFC_CUR_KI,         \
                                PFC_CUR_KD,         \
                                PFC_CUR_ERR_MAX,     \
                                PFC_CUR_ERR_MIN,     \
                                PFC_CUR_ERR_INTEGRAL_MAX,  \
                                PFC_CUR_ERR_INTEGRAL_MIN,  \
                                PFC_CUR_OUT_MAX,     \
                                PFC_CUR_OUT_MIN,     \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                0,                            \
                                PFC_CUR_PERIOD_VALUE,    \
                                (void (*)( unsigned int ))PFC_PID_Ctrl}
                              
                                                                
void PID_Ctrl(PID_Ctrl_Var_t *PID_Info);
void PFC_PID_Ctrl(PID_Ctrl_Var_t *PID_Info);
                                
extern PID_Ctrl_Var_t INV_PID_Vol;
extern PID_Ctrl_Var_t INV_PID_Cur; 
extern PID_Ctrl_Var_t INV_PID_DCIM;                                 
extern PID_Ctrl_Var_t INV_PID_Power;
extern PID_Ctrl_Var_t PFC_PID_Vol;
extern PID_Ctrl_Var_t PFC_PID_Cur; 
                                                                

                                                                
                            
#endif 
/*-------------------------------------------------------------------------------------
 *  No more.
 *------------------------------------------------------------------------------------*/
