;/**************************************************************************//**
; * @file     startup_BAT32G139.s
; * @brief    CMSIS Cortex-M ARMv6-M based Core Device Startup File for
; *           Device BAT32G139
; * @version  V1.00
; * @date     2019/04/24
; ******************************************************************************/
;/*
; * Copyright (c) 2009-2016 ARM Limited. All rights reserved.
; *
; * SPDX-License-Identifier: Apache-2.0
; *
; * Licensed under the Apache License, Version 2.0 (the License); you may
; * not use this file except in compliance with the License.
; * You may obtain a copy of the License at
; *
; * www.apache.org/licenses/LICENSE-2.0
; *
; * Unless required by applicable law or agreed to in writing, software
; * distributed under the License is distributed on an AS IS BASIS, WITHOUT
; * WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
; * See the License for the specific language governing permissions and
; * limitations under the License.
; */
;/*

;//-------- <<< Use Configuration Wizard in Context Menu >>> ------------------
;*/


; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>



; Vector Table Mapped to Address 0 at Reset

                AREA    RESET_ram, DATA, READONLY
                EXPORT  __Vectors_ram
					
                EXPORT  __Vectors_Size_ram

__Vectors_ram       DCD     0              ; Top of Stack
                DCD     0             ; Reset Handler
                DCD     NMI_Handler               ; NMI Handler
                DCD     HardFault_Handler         ; Hard Fault Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     SVC_Handler               ; SVCall Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     PendSV_Handler            ; PendSV Handler
                DCD     SysTick_Handler           ; SysTick Handler

                ; External Interrupts
; ToDo:  Add here the vectors for the device specific external interrupts handler
                DCD     IRQ00_Handler       	  ;  LVI IRQ 
                DCD     IRQ01_Handler       	  ;  INTP0 or INTP6  IRQ 
                DCD     IRQ02_Handler       	  ;  INTP1 or INTP7  IRQ 
                DCD     IRQ03_Handler       	  ;  INTP2 or INTP8  IRQ 
                DCD     IRQ04_Handler       	  ;  INTP3 or INTP9  IRQ 
                DCD     IRQ05_Handler       	  ;  INTP4 or INTP10 IRQ 
                DCD     IRQ06_Handler       	  ;  INTP5 or INTP11 IRQ 
                DCD     IRQ07_Handler       	  ;  ST2/SPI20/IIC20 IRQ
                DCD     IRQ08_Handler       	  ;  SR2/SPI21/IIC21 IRQ
                DCD     IRQ09_Handler       	  ;  SRE2 IRQ 
                DCD     IRQ10_Handler       	  ;  ST0/SPI00/IIC00 IRQ
                DCD     IRQ11_Handler       	  ;  SR0/SPI01/IIC01 IRQ
                DCD     IRQ12_Handler       	  ;  SRE0 or TM01H IRQ 
                DCD     IRQ13_Handler       	  ;  ST1/SPI10/IIC10 IRQ
                DCD     IRQ14_Handler       	  ;  SR1/SPI11/IIC11 IRQ
                DCD     IRQ15_Handler       	  ;  SRE1 or TM03H IRQ 
                DCD     IRQ16_Handler       	  ;  IICA or DIV IRQ
                DCD     IRQ17_Handler       	  ;  TM00 IRQ
                DCD     IRQ18_Handler       	  ;  TM01 IRQ
                DCD     IRQ19_Handler       	  ;  TM02 IRQ
                DCD     IRQ20_Handler       	  ;  TM03 IRQ
                DCD     IRQ21_Handler       	  ;  ADC IRQ
                DCD     IRQ22_Handler       	  ;  RTC or IT IRQ
                DCD     IRQ23_Handler       	  ;  KEY IRQ
                DCD     IRQ24_Handler       	  ;  CMP0 IRQ
                DCD     IRQ25_Handler       	  ;  CMP1 IRQ
                DCD     IRQ26_Handler       	  ;  TMA IRQ
                DCD     IRQ27_Handler       	  ;  TMM0 IRQ
                DCD     IRQ28_Handler       	  ;  TMM1 IRQ
                DCD     IRQ29_Handler       	  ;  TMB IRQ
                DCD     IRQ30_Handler       	  ;  TMC IRQ
                DCD     IRQ31_Handler       	  ;  FMC IRQ
__Vectors_End_ram

__Vectors_Size_ram  EQU     __Vectors_End_ram - __Vectors_ram

                AREA    |.text|, CODE, READONLY




                IMPORT     NMI_Handler               ; NMI Handler
                IMPORT     HardFault_Handler         ; Hard Fault Handler
                IMPORT     SVC_Handler               ; SVCall Handler
                IMPORT     PendSV_Handler            ; PendSV Handler
                IMPORT     SysTick_Handler           ; SysTick Handler


                IMPORT     IRQ00_Handler       	  [WEAK] 
                IMPORT     IRQ01_Handler       	  [WEAK]
                IMPORT     IRQ02_Handler       	  [WEAK]
                IMPORT     IRQ03_Handler       	  [WEAK]
                IMPORT     IRQ04_Handler       	  [WEAK]
                IMPORT     IRQ05_Handler       	  [WEAK] 
                IMPORT     IRQ06_Handler       	  [WEAK]
                IMPORT     IRQ07_Handler       	  [WEAK]
                IMPORT     IRQ08_Handler       	  [WEAK]
                IMPORT     IRQ09_Handler       	  [WEAK]
                IMPORT     IRQ10_Handler       	  [WEAK]
                IMPORT     IRQ11_Handler       	  [WEAK]
                IMPORT     IRQ12_Handler       	  [WEAK]
                IMPORT     IRQ13_Handler       	  ;  ST1/SPI10/IIC10 IRQ
                IMPORT     IRQ14_Handler       	  [WEAK]
                IMPORT     IRQ15_Handler       	  [WEAK] 
                IMPORT     IRQ16_Handler       	  [WEAK]
                IMPORT     IRQ17_Handler       	  [WEAK]
                IMPORT     IRQ18_Handler       	  [WEAK]
                IMPORT     IRQ19_Handler       	  [WEAK]
                IMPORT     IRQ20_Handler       	  [WEAK]
                IMPORT     IRQ21_Handler       	  [WEAK]
                IMPORT     IRQ22_Handler       	  [WEAK]
                IMPORT     IRQ23_Handler       	  [WEAK]
                IMPORT     IRQ24_Handler       	  [WEAK]
                IMPORT     IRQ25_Handler       	  [WEAK]
                IMPORT     IRQ26_Handler       	  [WEAK]
                IMPORT     IRQ27_Handler       	  [WEAK]
                IMPORT     IRQ28_Handler       	  [WEAK]
                IMPORT     IRQ29_Handler       	  [WEAK]
                IMPORT     IRQ30_Handler       	  [WEAK]
                IMPORT     IRQ31_Handler       	  [WEAK]


                END
