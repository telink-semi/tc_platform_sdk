/********************************************************************************************************
 * @file    main.c
 *
 * @brief   This is the source file for Telink MCU
 *
 * @author  Driver Group
 * @date    2018
 *
 * @par     Copyright (c) 2018, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#include "app_config.h"
#include "calibration.h"


extern void user_init(void);
extern void main_loop (void);


/**
 * @brief		This function serves to handle the interrupt of MCU
 * @param[in] 	none
 * @return 		none
 */
_attribute_ram_code_sec_noinline_ void irq_handler(void)
{

}


/**
 * @brief		This is main function
 * @param[in]	none
 * @return      none
 */
int main (void)   //must on ramcode
{
#if !((MCU_CORE_TC122X) || (MCU_CORE_TC123X))
#if(PM_MODE==SUSPEND_32K_XTAL_WAKEUP||PM_MODE==DEEP_32K_XTAL_WAKEUP||PM_MODE==DEEP_RET_32K_XTAL_WAKEUP)\
	||(PM_MODE==SUSPEND_LONG_32K_XTAL_WAKEUP||PM_MODE==DEEP_LONG_32K_XTAL_WAKEUP||PM_MODE==DEEP_RET_LONG_32K_XTAL_WAKEUP)
	blc_pm_select_external_32k_crystal();
#else
	blc_pm_select_internal_32k_crystal();
#endif
#endif
#if ((MCU_CORE_B85) || (MCU_CORE_B87))
	/**
	 * this MUST be called before PLATFORM_INIT (and before cpu_wakeup_init()), otherwise the software
	 * reboot status cannot be recognized correctly. If this mechanism is not used, pass
	 * PM_SOFT_REBOOT_STATUS_DISABLE (or do not call it at all) to keep DEEP_ANA_REG0 free for the user.
	 */
	pm_set_soft_reboot_status_en(PM_SOFT_REBOOT_STATUS_DISABLE);
#endif
    PLATFORM_INIT;

    CLOCK_INIT;

	user_init();

	while (1) {
		main_loop ();
	}
	return 0;
}
