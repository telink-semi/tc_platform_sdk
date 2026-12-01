/********************************************************************************************************
 * @file    driver_func_cfg.h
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
#ifndef DRIVER_FUNCTION_CONFIG_H_
#define DRIVER_FUNCTION_CONFIG_H_


/*
 * When flashing this version of the application SDK, enable this macro to access interfaces referenced via the ROM driver structure
 * through a dual-bin scheme using a structured approach, thereby conserving SRAM space.
 */
#define FLASH_SDK_RAM_SAVE_EN          0

/*
 * When this application does not use the BLE protocol stack, please configure the corresponding S file and link file.
 * After configuration, the BLE protocol stack-related data will not be moved to the RAM, thereby saving RAM space.
 */
#define FLASH_SDK_BLE_STACK_EN   		0	//Only for Robin A1, A3


#endif /* DRIVER_FUNCTION_CONFIG_H_ */
