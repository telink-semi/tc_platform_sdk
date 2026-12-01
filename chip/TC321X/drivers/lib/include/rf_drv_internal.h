/********************************************************************************************************
 * @file    rf_drv_internal.h
 *
 * @brief   This is the header file for TC321X
 *
 * @author  Driver Group
 * @date    2024
 *
 * @par     Copyright (c) 2024, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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

#ifndef _RF_DRV_INTERNAL_H_
#define _RF_DRV_INTERNAL_H_

/*TODO: only internal test, Modification is not permitted.*/
#define NEW_FS_CONFIG 1

/*fast settle only use 21us,Concise code*/
#define FS_ONLY_21US  1

#define RF_CURRENT_LEVEL_0 0x00    //low power mode
#define RF_CURRENT_LEVEL_1 0x01    //default mode
/*TODO: only internal test, Modification is not permitted.*/
#define RF_CURRENT     RF_CURRENT_LEVEL_1

/*
*This macro is defined to restore the use of hardware HPMC when debugging software issues.
*Note: According to the given design scheme, it is necessary to enable HPMC fitting+compensation values and only use this macro definition
*Used for internal debugging. When it is necessary to restore hardware HPMC, set this macro to 0 (modified by kun.he, confirmed by wenfeng.lou, 20250310)
*/
#define        RF_TX_HPMC_COMPENSATE_EN          1
/* This macro is used to select whether to use linear fitting or frequency point storage scheme for compensation scheme */
/* TODO:Temporarily unavailable, only for internal debugging purposes*/
#define        RF_TX_HPMC_LINEAR_FIT_EN          0
#define        RF_TX_HPMC_COMP_VAL               40
#define        RF_TX_HPMC_COMP_VAL_B             75

/*
 * This macro is defined to enable RX DCOC software calibration.
 * After opening this macro, the rf_mode_init() function uses DCOC software calibration to minimize the DC offset of the chip, thereby improving its out of band anti-interference ability (including DC offset).
 * This operation can restore the sensitivity performance of chips with larger DC offsets to the normal range. But it will increase the execution time of the rf_mode_init() function
 * Attention :
 * (1) When the macro definition RF_RX_DCOC_SOFTWARE_CAL_EN is set to 1, the execution time of rf_mode_init becomes longer.
 * */
#define        RF_RX_DCOC_SOFTWARE_CAL_EN        1

/*fix rx leakage.(modified by kun.he, confirmed by wenfeng.lou, 20260828)*/
#define        RF_LDO_VCO_COMP_EN                1
#define        RF_LDO_VCO_COMP_VAL              -4

#define     RF_MANUAL_AGC_MAX_GAIN          1
#define     REG_RF_ACCESS_CODE_GTH          REG_ADDR8(0x420)
#define     ACCESS_CODE_BASE_PIPE0          (0x800408)
#define     ACCESS_CODE_BASE_PIPE2          (0x800418)


#endif /* _RF_DRV_INTERNAL_H_ */
