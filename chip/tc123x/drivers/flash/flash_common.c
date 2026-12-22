/********************************************************************************************************
 * @file    flash_common.c
 *
 * @brief   This is the source file for TC123X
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
#include "flash_common.h"

/**
 *  If you add a new flash, you need to check the following location and add the corresponding flash model:
	#1 need to add flash_midxxx.c and flash_midxxx.h to the driver/flash directory, and introduce the header file flash_midxxx.h into flash_type.h.
	#2 need to add the corresponding mid to flash_mid_e in flash.h to check if Flash_CapacityDef contains the size of the added flash.
	#3 Check that flash_get_vendor() in flash.c and flash_vendor_e in flash.h already contain the added flash model.
	#4 need to add the corresponding mid in flash_support_mid[], and the Flash Type/uid CMD/MID/Company/Sector Erase Time(MAX) in the following table.
	#5 need to add a flash test area of corresponding size in Test_Demo/app_flash_test.c.
	#6 need to add the corresponding new flash to Flash_Deno/app.c in flash_lock()/flash_unlock(), as well as add the implementation of flash_midxxx_test()
	and add the case of flash_midxxx_test() in user_init().
	#7 If you add new flash (especially ZB), you need to confirm the new model, whether there is a problem that the lower the flash voltage, the longer the flash write time (BLE need to write 16bytes time is less than 200us),
	   if there is a problem, you need to modify the user_read_flash_value_calib function.(added by xiaobin.huang 20240802)
    #8 When adding new flash, you need to confirm the maximum operating current, not greater than 10mA. the larger the load on the LDO of the flash of the TC123X, the lower the VDD_F voltage will be,
       the present voltage settings are in accordance with the maximum operating current of the flash is evaluated at 10mA, if the maximum operating current is greater than 10mA, you need to re-assessment.(added by xiaobin.huang 20240802)
	#9 Due to the high power supply voltage of VDDF(greater than 2.0V), the TC123X can only use wide-voltage Flash. Issue:RAP-3.

    If add flash type, need pay attention to the read uid command and the bit number of status register
	Flash Type            uid CMD   MID         Company   Sector Erase Time(MAX)
	P25Q40SU              0x4b      0x136085    PUYA      30ms
	P25Q80SU              0x4b      0x146085    PUYA      20ms
	TH25Q80U              0x4b      0x1471cd    TSINGTENG 2ms
	P25Q16SU              0x4b      0x156085    PUYA      30ms
	ZB25WD80C             0x4b      0x0114325E  ZB        500ms
	UC25WQ20IBG           0x4b      0x011260B3  UCUN      8ms
	UC25WD20              0x4b      0x1260b3    UCUN      20ms
	UC25WD40IB            0x4b      0x1360b3    UCUN      20ms
	P25D24U               0x4b      0x124585    PUYA      20ms
	TH25D40UC             0x4b      0x1371cd    TSINGTENG 20ms
	TH25D20UB             0x4b      0x1271cd    TSINGTENG 20ms
 */
const flash_hal_handler_t flash_list[] = {
	//128K
	{0x114485,flash_get_lock_block_mid114485, flash_unlock_mid114485, flash_lock_mid114485,FLASH_LOCK_LOW_64K_MID114485},
	{0x1164c8,flash_get_lock_block_mid1164c8, flash_unlock_mid1164c8, flash_lock_mid1164c8,FLASH_LOCK_LOW_64K_MID1164C8},
	//256K
	{0x124585,flash_get_lock_block_mid124585, flash_unlock_mid124585, flash_lock_mid124585,FLASH_LOCK_LOW_128K_MID124585},
	{0x1260b3,flash_get_lock_block_mid1260b3, flash_unlock_mid1260b3, flash_lock_mid1260b3,FLASH_LOCK_LOW_128K_MID1260B3},
	{0x1271cd,flash_get_lock_block_mid1271cd, flash_unlock_mid1271cd, flash_lock_mid1271cd,FLASH_LOCK_LOW_128K_MID1271CD},
	{0x011260b3,flash_get_lock_block_mid011260b3, flash_unlock_mid011260b3, flash_lock_mid011260b3,FLASH_LOCK_LOW_128K_MID011260B3},
	//512K
	{0x1360b3,flash_get_lock_block_mid1360b3, flash_unlock_mid1360b3, flash_lock_mid1360b3,FLASH_LOCK_LOW_256K_MID1360B3},
	{0x136085,flash_get_lock_block_mid136085, flash_unlock_mid136085, flash_lock_mid136085,FLASH_LOCK_LOW_256K_MID136085},
	{0x1371cd,flash_get_lock_block_mid1371cd, flash_unlock_mid1371cd, flash_lock_mid1371cd,FLASH_LOCK_LOW_256K_MID1371CD},
	//1M
	{0x146085,flash_get_lock_block_mid146085, flash_unlock_mid146085, flash_lock_mid146085,FLASH_LOCK_LOW_512K_MID146085},
	{0x1471cd,flash_get_lock_block_mid1471cd, flash_unlock_mid1471cd, flash_lock_mid1471cd,FLASH_LOCK_LOW_512K_MID1471cd},
	{0x0114325E,flash_get_lock_block_mid0114325e, flash_unlock_mid0114325e, flash_lock_mid0114325e,FLASH_LOCK_LOW_512K_MID0114325E},
	//2M
	{0x156085,flash_get_lock_block_mid156085, flash_unlock_mid156085, flash_lock_mid156085,FLASH_LOCK_LOW_1M_MID156085},
};

const unsigned int FLASH_CNT = sizeof(flash_list)/sizeof(flash_hal_handler_t);

/**
 * @brief		This function serves to read flash mid and uid,and check the correctness of mid and uid.
 * @param[out]	flash_mid	- Flash Manufacturer ID.
 * @param[out]	flash_uid	- Flash Unique ID.
 * @return		0: flash no uid or not a known flash model 	 1:the flash model is known and the uid is read.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
int flash_read_mid_uid_with_check(unsigned int *flash_mid, unsigned char *flash_uid)
{
	unsigned char no_uid[16]={0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01,0x51,0x01};
	int i,f_cnt=0;
	*flash_mid = flash_read_mid();

	for(i=0; i<FLASH_CNT; i++){
		if(flash_list[i].mid == *flash_mid){
			flash_read_uid(FLASH_READ_UID_CMD_GD_PUYA_ZB_TH, (unsigned char *)flash_uid);
			break;
		}
	}
	if(i == FLASH_CNT){
		return 0;
	}

	for(i=0; i<16; i++){
		if(flash_uid[i] == no_uid[i]){
			f_cnt++;
		}
	}

	if(f_cnt == 16){	//no uid flash
		return 0;
	}else{
		return 1;
	}
}
