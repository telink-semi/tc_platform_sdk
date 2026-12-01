/********************************************************************************************************
 * @file    sys.h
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

#define MIN_SYS            0

/**********************************************************************************************************************
 *                                         global constants                                                           *
 *********************************************************************************************************************/

/**********************************************************************************************************************
 *                                           global macro                                                             *
 *********************************************************************************************************************/
/**
 * @brief instruction delay
 */

#define     _ASM_NOP_			asm("tnop")

#define		CLOCK_DLY_1_CYC    _ASM_NOP_
#define		CLOCK_DLY_2_CYC    _ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_3_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_4_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_5_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_6_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_7_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_8_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_9_CYC    _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_
#define		CLOCK_DLY_10_CYC   _ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_;_ASM_NOP_


#define     FPGA               0

/**********************************************************************************************************************
 *                                         global data type                                                           *
 *********************************************************************************************************************/

/**
 * @brief:  External 24M crystal using internal or external capacitors
 * @note:   If the software configuration and hardware board does not match,
 *          it may lead to the following problems:
 *          crystal clock frequency is not allowed,  slow crystal vibration caused by the chip reset, etc.
 */
typedef enum
{
    INTERNAL_CAP_XTAL24M = 0, /**<    Use the chip's internal crystal capacitors,
                                 <p>  hardware boards can not have 24M crystal matching capacitors */
    EXTERNAL_CAP_XTAL24M = 1, /**<    Use an external crystal capacitor,
                                 <p>  the hardware board needs to have a matching capacitor for the 24M crystal,
                                 <p>  the program will turn off the chip's internal capacitor */
}cap_typedef_e;

/**
 * @brief   Power type for different application
 */
typedef enum
{
	LDO_MODE 		=0x40,	//LDO mode
	DCDC_LDO_MODE	=0x41,	//DCDC_LDO mode
}POWER_MODE_TypeDef;

/**
 * @brief   chip version.
 * @note    this value should confirm when chip reversion.
 */
typedef enum
{
    CHIP_VERSION_A0 = 0x00,
    CHIP_VERSION_A1 = 0x01,
    CHIP_VERSION_A2 = 0x02,
    CHIP_VERSION_A3 = 0x03,
    CHIP_VERSION_A4 = 0x04,
} sys_chip_version_e;

/**********************************************************************************************************************
 *                                     global variable declaration                                                    *
 *********************************************************************************************************************/

#if USE_ROM_LIB_A1
#define g_chip_version  (*(unsigned char *)(0x00841f71))
#elif USE_ROM_LIB_A2
#define g_chip_version  (*(unsigned char *)(0x00841da2))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define g_chip_version  (*(unsigned char *)(0x00841f75))
#else
extern unsigned char g_chip_version;
#endif

#if USE_ROM_LIB_A1
#define g_retention_ldo_trim  (*(unsigned char *)(0x0084187d))
#elif USE_ROM_LIB_A2
#define g_retention_ldo_trim  (*(unsigned char *)(0x008417bd))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define g_retention_ldo_trim  (*(unsigned char *)(0x008418ff))
#else
extern _attribute_data_retention_ unsigned char g_retention_ldo_trim;
#endif

#if USE_ROM_LIB_A1
#define g_dig_ldo_top_capless  (*(unsigned char *)(0x0084187c))
#elif USE_ROM_LIB_A2
#define g_dig_ldo_top_capless  (*(unsigned char *)(0x008417bc))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define g_dig_ldo_top_capless  (*(unsigned char *)(0x008418fe))
#else
extern _attribute_data_retention_ unsigned char g_dig_ldo_top_capless;
#endif

#if USE_ROM_LIB_A1
#elif USE_ROM_LIB_A2
#define g_reg_0x35  (*(unsigned char *)(0x008417be))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define g_reg_0x35  (*(unsigned char *)(0x00841900))
#else
extern _attribute_data_retention_ unsigned char g_reg_0x35;
#endif

/**********************************************************************************************************************
 *                                      global function prototype                                                     *
 *********************************************************************************************************************/

/**
 * @brief   This function serves to reboot chip.
 * @param   none.
 * @return  none.
 */
#if USE_ROM_LIB_A1
#define start_reboot  (*(void (*)(void))(0x000150b4))
#elif USE_ROM_LIB_A2
#define start_reboot  (*(void (*)(void))(0x000167c0))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define start_reboot  (*(void (*)(void))(0x000150fc))
#else
void start_reboot(void);
#endif

/**
 * @brief   This function serves to initialize MCU
 * @param   xtal - set crystal for different application.
 * @return  none
 * @note    1. In version A0, the chip cannot be lower than 2.2V when it is powered on for the first time.
 *              After calling this function, g_chip_version is the version number recorded.
 *          2. For crystal oscillators with very slow start-up or poor quality, after calling this function,
 *              a reboot will be triggered (whether a reboot has occurred can be judged by using DEEP_ANA_REG0[bit1]).
 *              For the case where the crystal oscillator used is very slow to start, you can call the pm_set_wakeup_time_param()
 *              to adjust the waiting time for the crystal oscillator to start before calling the cpu_wakeup_init().
 *              When this time is adjusted to meet the crystal oscillator requirements, it will not reboot.
 *          3. When this function called after power on or deep sleep wakeup, it will cost about 6~7ms for perform 32k RC calibration.
 *              If do not want this logic, you can check the usage and precautions of cpu_wakeup_init_calib_32k_rc_cfg().
 */
#if USE_ROM_LIB_A1
#define cpu_wakeup_init  (*(void (*)(cap_typedef_e cap))(0x000150f8))
#elif USE_ROM_LIB_A2
#define cpu_wakeup_init  (*(void (*)(cap_typedef_e cap))(0x00016804))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define cpu_wakeup_init  (*(void (*)(cap_typedef_e cap))(0x00015140))
#else
_attribute_ram_code_sec_noinline_ void cpu_wakeup_init(cap_typedef_e cap);
#endif

/**
 * @brief     this function servers to manual set crystal.
 * @param[in] none.
 * @return    none.
 * @note      This function can only used when cclk is 24M RC cause the function execution process will power down the 24M crystal.
 */
#if USE_ROM_LIB_A1
#define crystal_manual_settle  (*(void (*)(void))(0x000150cc))
#elif USE_ROM_LIB_A2
#define crystal_manual_settle  (*(void (*)(void))(0x000167d8))
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
#define crystal_manual_settle  (*(void (*)(void))(0x00015114))
#else
_attribute_ram_code_sec_noinline_ void crystal_manual_settle(void);
#endif

/**
 * @brief     This function performs to configure whether to calibrate the 32k rc in the cpu_wakeup_init() when power-on or wakeup from deep sleep mode.If wakeup from deep retention sleep mode will not calibrate.
 * @param[in] calib_flag - Choose whether to calibrate the 32k rc or not.
 *                      1 - calibrate; 0 - not calibrate
 * @return    none
 * @note      This function will not take effect until it is called before cpu_wakeup_init().
 */
void cpu_wakeup_init_calib_32k_rc_cfg(char calib_flag);

#if MIN_SYS
/**
 * @brief     This function serves to initial minimal system.
 * @param[in] none.
 * @return    none.
 */
void sys_init_min_sys(void);    //must on ramcode
#endif
