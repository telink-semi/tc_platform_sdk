/********************************************************************************************************
 * @file    flash_mid1340c4.h
 *
 * @brief   This is the header file for TC321X
 *
 * @author  Driver Group
 * @date    2026
 *
 * @par     Copyright (c) 2026, Telink Semiconductor (Shanghai) Co., Ltd. ("TELINK")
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
#ifndef __MID1340C4_H__
#define __MID1340C4_H__

/*
 * @brief     MID = 0x1340c4 Flash include GT25Q40D.
 */


/**
 * @brief   define the section of the protected memory area which is read-only and unalterable.
 * @note    when data protection, only enumeration items in mid1340c4_lock_block_e can be selected,
 *          to ensure that the values returned by the interface flash_get_lock_block_mid1340c4 are in the mid1340c4_lock_block_e.
 */
typedef enum{
	//---------------- CMP bit = 0---------------//
	FLASH_LOCK_NONE_MID1340C4			=	0x0000,	//000000h-000000h	//0x0020 0x407c...
	FLASH_LOCK_UP_64K_MID1340C4			=	0x0004,	//070000h-07FFFFh
	FLASH_LOCK_UP_128K_MID1340C4		=	0x0008,	//060000h-07FFFFh
	FLASH_LOCK_UP_256K_MID1340C4		=	0x000c,	//040000h-07FFFFh	//0x402c
	FLASH_LOCK_LOW_64K_MID1340C4		=	0x0024,	//000000h-00FFFFh
	FLASH_LOCK_LOW_128K_MID1340C4		=	0x0028,	//000000h-01FFFFh
	FLASH_LOCK_LOW_256K_MID1340C4		=	0x002c,	//000000h-03FFFFh	//0x400c
	FLASH_LOCK_UP_4K_MID1340C4			=	0x0044,	//07F000h-07FFFFh
	FLASH_LOCK_UP_8K_MID1340C4			=	0x0048,	//07E000h-07FFFFh
	FLASH_LOCK_UP_16K_MID1340C4			=	0x004c,	//07C000h-07FFFFh
	FLASH_LOCK_UP_32K_MID1340C4			=	0x0050,	//078000h-07FFFFh	//0x0054
	FLASH_LOCK_LOW_4K_MID1340C4			=	0x0064,	//000000h-000FFFh
	FLASH_LOCK_LOW_8K_MID1340C4			=	0x0068,	//000000h-001FFFh
	FLASH_LOCK_LOW_16K_MID1340C4		=	0x006c,	//000000h-003FFFh
	FLASH_LOCK_LOW_32K_MID1340C4		=	0x0070,	//000000h-007FFFh	//0x0074
	//---------------- CMP bit = 1---------------//
	FLASH_LOCK_LOW_448K_MID1340C4		=	0x4004,	//000000h-06FFFFh
	FLASH_LOCK_LOW_384K_MID1340C4		=	0x4008,	//000000h-05FFFFh
	FLASH_LOCK_UP_448K_MID1340C4		=	0x4024,	//010000h-07FFFFh
	FLASH_LOCK_UP_384K_MID1340C4		=	0x4028,	//020000h-07FFFFh
	FLASH_LOCK_LOW_508K_MID1340C4		=	0x4044,	//000000h-07EFFFh
	FLASH_LOCK_LOW_504K_MID1340C4		=	0x4048,	//000000h-07DFFFh
	FLASH_LOCK_LOW_496K_MID1340C4		=	0x404c,	//000000h-07BFFFh
	FLASH_LOCK_LOW_480K_MID1340C4		=	0x4050,	//000000h-077FFFh	//0x4054
	FLASH_LOCK_UP_508K_MID1340C4		=	0x4064,	//001000h-07FFFFh
	FLASH_LOCK_UP_504K_MID1340C4		=	0x4068,	//002000h-07FFFFh
	FLASH_LOCK_UP_496K_MID1340C4		=	0x406c,	//004000h-07FFFFh
	FLASH_LOCK_UP_480K_MID1340C4		=	0x4070,	//008000h-07FFFFh	//0x4074
	FLASH_LOCK_ALL_512K_MID1340C4		=	0x007c,	//000000h-07FFFFh	//0x4000 0x4040 0x4020 0x4060...
}mid1340c4_lock_block_e;

/**
 * @brief     The starting address of the Security Registers.
 */
typedef enum{
	FLASH_OTP_0x000000_256B_MID1340C4	=	0x000000,	//000000h-0000FFh
	FLASH_OTP_0x000100_256B_MID1340C4	=	0x000100,	//000100h-0001FFh
	FLASH_OTP_0x000200_256B_MID1340C4	=	0x000200,	//000200h-0002FFh
	FLASH_OTP_0x000300_256B_MID1340C4	=	0x000300,	//000300h-0003FFh
}mid1340c4_otp_block_e;

/**
 * @brief     the lock area of the Security Registers.
 * @note      There is only one LB bit(S10) in the Status Register-2 of GT25Q40D,once it is set to 1,
 *            all the 4 security registers(000000h-0003FFh)will be locked and become read-only permanently.
 */
typedef enum{
	FLASH_LOCK_OTP_0x000000_1024B_MID1340C4	=	0x0400,	//000000h-0003FFh
}mid1340c4_lock_otp_e;

/**
 * @brief     the range of bits to be modified when writing status.
 */
typedef enum{
	FLASH_WRITE_STATUS_BP_MID1340C4		=	0x407c,
	FLASH_WRITE_STATUS_QE_MID1340C4		=	0x0200,
	FLASH_WRITE_STATUS_OTP_MID1340C4	=	0x0400,
	
	/*Related to flash hardware protection.When using this function, you need to pay attention. 
	 *If the #WP pin of the flash is grounded and the hardware protection is set at this time, 
	 *the status register of the flash will be locked and irreversible.*/
	FLASH_WRITE_STATUS_SRP_MID1340C4	= 	0x0180, 
}mid1340c4_write_status_bit_e;


/**
 * @brief 		This function reads the status of flash.
 * @return 		the value of status.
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
unsigned short flash_read_status_mid1340c4(void);

/**
 * @brief 		This function write the status of flash.
 * @param[in]  	data	- the status value of the flash after the mask.
 * @param[in]  	mask    - mid1340c4_write_status_mask_e.
 * @return 		1: success, 0: error, 2: parameter error.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the status registers is 100,000 cycles, and read operations do not affect the endurance.
 *              Exceeding this limit may cause the status register data to be stored incorrectly, please avoid unnecessary frequent writes.
 */
unsigned char flash_write_status_mid1340c4(unsigned short data, unsigned int mask);

/**
 * @brief 		This function serves to set the protection area of the flash.
 * @param[in]   data	- mid1340c4_lock_block_e.
 * @return 		1: success, 0: error, 2: parameter error.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the status registers is 100,000 cycles, and read operations do not affect the endurance.
 *              Exceeding this limit may cause the status register data to be stored incorrectly, please avoid unnecessary frequent writes.
 */
unsigned char flash_lock_mid1340c4(unsigned int data);

/**
 * @brief 		This function serves to flash release protection.
 * @return 		1: success, 0: error, 2: parameter error.
 * @note        Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 *
 *              Attention: The erase/write endurance of the status registers is 100,000 cycles, and read operations do not affect the endurance.
 *              Exceeding this limit may cause the status register data to be stored incorrectly, please avoid unnecessary frequent writes.
 */
unsigned char flash_unlock_mid1340c4(void);

/**
 * @brief 		This function serves to get the protection area of the flash.
 * @return 		mid1340c4_lock_block_e.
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
unsigned int flash_get_lock_block_mid1340c4(void);
/**
 * @brief 		This function serves to read data from the Security Registers of the flash.
 * @param[in]   addr	- the start address of the Security Registers.
 *						the address of the  Security Registers #1 0x000000-0x0000ff
 *						the address of the  Security Registers #2 0x000100-0x0001ff
 *						the address of the  Security Registers #3 0x000200-0x0002ff
 *						the address of the  Security Registers #4 0x000300-0x0003ff
 * @param[in]   len		- the length of the content to be read.
 * @param[out]  buf		- the starting address of the content to be read.
 * @return 		none.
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
void flash_read_otp_mid1340c4(unsigned long addr, unsigned long len, unsigned char* buf);

/**
 * @brief 		This function serves to write data to the Security Registers of the flash you choose.
 * @param[in]   addr	- the start address of the Security Registers.
 *						the address of the  Security Registers #1 0x000000-0x0000ff
 *						the address of the  Security Registers #2 0x000100-0x0001ff
 *						the address of the  Security Registers #3 0x000200-0x0002ff
 *						the address of the  Security Registers #4 0x000300-0x0003ff
 * @param[in]   len		- the length of content to be written.
 * @param[in]   buf		- the starting address of the content to be written.
 * @return 		none.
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
void flash_write_otp_mid1340c4(unsigned long addr, unsigned long len, unsigned char *buf);

/**
 * @brief 		This function serves to erase the data of the Security Registers that you choose.
 * 				You can erase 512-byte one time.
 * @param[in]   addr	- the address that you want to erase.
 *						the address of the  Security Registers #1,#2 0x000000
 *						the address of the  Security Registers #3,#4 0x000200
 * @return 		none.
 * @note		Even you choose the middle area of the Security Registers,it will erase the whole area.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
void flash_erase_otp_mid1340c4(mid1340c4_otp_block_e addr);

/**
 * @brief 		This function serves to provide the write protect control to the Security Registers.
 * @param[in]   data	- the lock area of the Security Registers.
 * @return 		1: success, 0: error, 2: parameter error.
 * @note		once it is set to 1, all the Security Registers will become read-only permanently,
 * 				you can't write or erase the area anymore.
 *
 *              Attention: Before calling the FLASH function, please check the power supply voltage of the chip.
 *              Only if the detected voltage is greater than the safe voltage value, the FLASH function can be called.
 *              Taking into account the factors such as power supply fluctuations, the safe voltage value needs to be greater
 *              than the minimum chip operating voltage. For the specific value, please make a reasonable setting according
 *              to the specific application and hardware circuit.
 *
 *              Risk description: When the chip power supply voltage is relatively low, due to the unstable power supply,
 *              there may be a risk of error in the operation of the flash (especially for the write and erase operations.
 *              If an abnormality occurs, the firmware and user data may be rewritten, resulting in the final Product failure)
 */
unsigned char flash_lock_otp_mid1340c4(mid1340c4_lock_otp_e data);


#endif
