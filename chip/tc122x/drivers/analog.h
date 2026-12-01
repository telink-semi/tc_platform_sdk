/********************************************************************************************************
 * @file    analog.h
 *
 * @brief   This is the header file for TC122X
 *
 * @author  Driver Group
 * @date    2025
 *
 * @par     Copyright (c) 2025, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
 *
 *          Licensed under the Apache License, Version 2.0 (the "License");
 *          you may not use this file except in compliance with the License.
 *          You may obtain a copy of the License at
 *
 *              http://www.apache.org/licenses/LICENSE-2.0
 *
 *          Unless required by applicable law or agreed to in writing, software
 *          distributed under the License is distributed on an "AS IS" BASIS,
 *          WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *          See the License for the specific language governing permissions and
 *          limitations under the License.
 *
 *******************************************************************************************************/
#pragma once

#include "compiler.h"
#include "driver_func_cfg.h"

/**
 * @brief      This function serves to analog register read.
 * @param[in]  addr - address need to be read.
 * @return     the result of read.
 */
#if USE_ROM_LIB_A1
#define analog_read  (*(unsigned char (*)(unsigned char addr))(0x00015264))
#elif USE_ROM_LIB_A2
#define analog_read  (*(unsigned char (*)(unsigned char addr))(0x00016d64))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define analog_read  (*(unsigned char (*)(unsigned char addr))(0x000152e0))
#else
unsigned char analog_read(unsigned char addr);
#endif

/**
 * @brief      This function serves to analog register write.
 * @param[in]  addr - address need to be write.
 * @param[in]  v - the value need to be write.
 * @return     none.
 */
#if USE_ROM_LIB_A1
#define analog_write  (*(void (*)(unsigned char addr, unsigned char v))(0x000152a0))
#elif USE_ROM_LIB_A2
#define analog_write  (*(void (*)(unsigned char addr, unsigned char v))(0x00016da4))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define analog_write  (*(void (*)(unsigned char addr, unsigned char v))(0x0001531c))
#else
void analog_write(unsigned char addr, unsigned char v);
#endif

#define  WriteAnalogReg  analog_write
#define  ReadAnalogReg   analog_read
