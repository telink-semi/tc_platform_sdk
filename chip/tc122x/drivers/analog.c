/********************************************************************************************************
 * @file    analog.c
 *
 * @brief   This is the source file for TC122X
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
#include "analog.h"
#include "driver_func_cfg.h"
#include "compiler.h"
#include "register.h"
#include "irq.h"

/**
 * @brief      This function serves to wait for analog register ready.
 * @param[in]  none.
 * @return     none.
 */
#if !(USE_ROM_LIB_A1 || USE_ROM_LIB_A2 || USE_ROM_LIB_A3 || USE_ROM_LIB_A4)
static _always_inline void analog_wait(void)
{
	while(reg_ana_ctrl & FLD_ANA_BUSY){}
}
#endif

/**
 * @brief      This function serves to analog register read.
 * @param[in]  addr - address need to be read.
 * @return     the result of read.
 */
#if !(USE_ROM_LIB_A1 || USE_ROM_LIB_A2 || USE_ROM_LIB_A3 || USE_ROM_LIB_A4)
_attribute_ram_code_sec_noinline_ unsigned char analog_read(unsigned char addr)
{
	unsigned char r = irq_disable();

	reg_ana_addr = addr;
	reg_ana_ctrl = (FLD_ANA_START);
	analog_wait();
	unsigned char data = reg_ana_data;
	reg_ana_ctrl = 0;
	irq_restore(r);
	return data;
}
#endif

/**
 * @brief      This function serves to analog register write.
 * @param[in]  addr - address need to be write.
 * @param[in]  v - the value need to be write.
 * @return     none.
 */
#if !(USE_ROM_LIB_A1 || USE_ROM_LIB_A2 || USE_ROM_LIB_A3 || USE_ROM_LIB_A4)
_attribute_ram_code_sec_noinline_ void analog_write(unsigned char addr, unsigned char v)
{
	unsigned char r = irq_disable();

	reg_ana_addr = addr;
	reg_ana_data = v;
	reg_ana_ctrl = (FLD_ANA_START | FLD_ANA_RW);
	analog_wait();
	reg_ana_ctrl = 0;
	irq_restore(r);
}
#endif

