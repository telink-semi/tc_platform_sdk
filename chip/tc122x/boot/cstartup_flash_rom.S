/********************************************************************************************************
 * @file    cstartup_flash_rom.S
 *
 * @brief   This is the boot file for TC122X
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
#ifdef MCU_STARTUP_FLASH_ROM

#ifndef IRQ_STK_SIZE
#define	IRQ_STK_SIZE		0x120
#endif

#if USE_ROM_LIB_A1
	.equ rom__start_data_,  0x00841840
	.equ rom__end_data_,  0x00841a80
	.equ rom__start_bss_,  0x00841a80
	.equ rom__end_bss_,  0x00841fe8
	.equ rom__dstored_,  0x00017c64
#elif USE_ROM_LIB_A2
	.equ rom__start_data_,  0x00841500
	.equ rom__end_data_,  0x00841a10
	.equ rom__start_bss_,  0x00841a10
	.equ rom__end_bss_,  0x00841dd3
	.equ rom__dstored_,  0x00017448
#elif USE_ROM_LIB_A3 || USE_ROM_LIB_A4
	.equ rom__start_data_,  0x008418c0
	.equ rom__end_data_,  0x00841ad0
	.equ rom__start_bss_,  0x00841ad0
	.equ rom__end_bss_,  0x00841ff0
	.equ rom__dstored_,  0x00017c9c
#endif

#if !FLASH_SDK_BLE_STACK_EN
	.equ irq_stk_end,	rom__start_data_
	.equ stk_end,		(irq_stk_end - IRQ_STK_SIZE)
	.equ stk_start,		_end_bss_
#else
	.equ irq_stk_end,	0x00841f70
	.equ stk_end,		(irq_stk_end - IRQ_STK_SIZE)
	.equ stk_start,		0x00841ad4
#endif

#define  IC_TAG_CACHE_ADDR_EQU_EN    	0

	.code	16
@********************************************************************************************************
@                                           MACROS AND DEFINIITIONS
@********************************************************************************************************

					@ Mode, correspords to bits 0-5 in CPSR
	.equ MODE_BITS,		0x1F	@ Bit mask for mode bits in CPSR
	.equ IRQ_MODE, 		0x12	@ Interrupt Request mode
	.equ SVC_MODE, 		0x13	@ Supervisor mode 

	.equ __LOAD_FLASH, 	1
	.equ __LOAD_DUT, 	0
	.equ __LOAD_RAM, 	0
@********************************************************************************************************
@                                            TC32 EXCEPTION VECTORS
@********************************************************************************************************

	.section	.vectors,"ax"
	.global		__reset
	.global	 	__irq
	.global 	__start
	.global		__LOAD_RAM
	.global		__LOAD_DUT
	.global		__LOAD_FLASH

__start:					@ MUST,  referenced by boot.link

	.extern irq_handler
	.extern firmwareVersion
	.extern  _ramcode_size_div_16_
	.extern  _ramcode_size_div_256_
	.extern  _ramcode_size_div_16_align_256_
	.extern  _ramcode_size_align_256_
	.extern  _ramcode_size_align_
	.extern  _ictag_start_
	.extern  _ictag_end_

	.org 0x0
	tj	__reset
	.org 0x8
	.word	(0x544c4e4b)
	@Boot will write the value here to the digital register 0x602, mainly the difference of 0x602[4],
	@write 1 to fetch instructions from otp, and write 0 to fetch instructions from flash;
	.word	(0x00880000 + _ramcode_size_div_16_align_256_)

	.org 0x10
	tj		__irq
	.org 0x14
	.word	(0x00008278)
	.org 0x18
	.word	(_bin_size_)
	.extern  main

	.org 0x20

	.global	start_suspend
	.thumb_func
	.type	start_suspend, %function

#if !(USE_ROM_LIB_A1 || USE_ROM_LIB_A2 || USE_ROM_LIB_A3 || USE_ROM_LIB_A4)
start_suspend:						@ instruction cache address + 0x58: 0x3c16 * 4 = 0xf058
	tpush   	{r2-r3}

    tmovs		r2, #129				@0x81
    tloadr		r3, __suspend_data      @0x80006f
    tstorerb	r2, [r3, #0]		@*(volatile unsigned char *)0x80006f = 0x81

    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8
    tmov	r8, r8

    tpop	{r2-r3}
    tjex	lr
	.align 4
__suspend_data:
	.word   (0x80006f)
#endif

__reset:

#if !FLASH_SDK_BLE_STACK_EN
@********************************************************************************************************
@                              		 FILL STACK WITH 0xFF
@********************************************************************************************************
	tloadr		r0, FLL_D						@r0 = 0xffffffff
	tloadr		r1, FLL_D+4						@r1 = stk_start = _end_bss_
	tloadr		r2, FLL_D+8						@r2 = irq_stk_end = rom__start_data_

FLL_STK:
	tcmp		r1, r2							@
	tjge		FLL_STK_END						@r1>=r2 jump to FLL_STK_END
	tstorer 	r0, [r1, #0]					@*(unsigned int*)(_start_data_)=0xffffffff
	tadd    	r1, #4							@r1 = r1+4
	tj			FLL_STK							@jump to FLL_STK
FLL_STK_END:
#endif

@********************************************************************************************************
@                              		 UPDATE SP UNDER IRQ/SVC MODE
@********************************************************************************************************
STACK_INIT_BEGIN:
	tloadr		r0, DAT0						@r0 = 0x12 IRQ
	tmcsr		r0								@CPSR=r0
	tloadr		r0, STACK_I					    @r0 = irq_stk_end
	tmov		r13, r0  						@r13/SP= r0    	update SP under IRQ mode

	tloadr		r0, DAT0 + 4					@r0 = 0x13 SVC
	tmcsr		r0								@CPSR=r0
	tloadr		r0, STACK_I + 4				    @r0 = stk_end = irq_stk_end - IRQ_STK_SIZE
	tmov		r13, r0  						@r13= r0		update SP under SVC mode
STACK_INIT_END:

@********************************************************************************************************
@                                    .BSS INITIALIZATION FOR 0
@********************************************************************************************************
	tmov		r0, #0							@r0 = 0
	tloadr		r1, BSS_I						@r1 = _start_bss_
	tloadr		r2, BSS_I + 4					@r2 = _end_bss_
ZERO_BSS_BEGIN:
	tcmp		r1, r2
	tjge		ZERO_BSS_END					@r1>=r2 jump to ZERO_BSS_END
	tstorer		r0, [r1, #0]					@*(unsigned int*)(_start_bss_)=r0=0
	tadd    	r1, #4							@r1 = r1 + 4
	tj			ZERO_BSS_BEGIN					@jump to ZERO_BSS_BEGIN
ZERO_BSS_END:

@********************************************************************************************************
@                                    IC TAG INITIALIZATION
@********************************************************************************************************
ZERO_TAG:
	tmov    	r0, #0
	tloadr		r1, IC_TAG_I					@r1 = _ictag_start_
	tloadr		r2, IC_TAG_I + 4				@r2 = _ictag_end_
ZERO_TAG_BEGIN:
	tcmp		r1, r2
	tjge		ZERO_TAG_END					@r1>=r2 jump to ZERO_TAG_END
	tstorer		r0, [r1, #0]					@*(unsigned int*)(_ictag_start_)=r0=0
	tadd    	r1, #4							@r1 = r1 + 4
	tj			ZERO_TAG_BEGIN					@jump to ZERO_TAG_BEGIN
ZERO_TAG_END:

@********************************************************************************************************
@                                    IC CACHE INITIALIZATION
@********************************************************************************************************

SET_IC:
	tloadr     	r1, CACHE_TAG_I				@ r1 = 0x80060c
	tloadr      r0, CACHE_TAG_I + 4			@ r0 = _ramcode_size_div_256_
//	tshftr      r0, r0,#8
	tstorerb	r0, [r1, #0]				@ *(unsigned int*)(0x80060c) = r0
#if !IC_TAG_CACHE_ADDR_EQU_EN
	tadd    	r0, #1						@ r0 = r0 + 1
#endif
	tstorerb	r0, [r1, #1]				@ *(unsigned int*)(0x80060d) = r0
SET_IC_END:

@********************************************************************************************************
@                                    RETENTION CHECK
@0x00800782 was set in flash_start_up. Even app in flash, rom run first, then flash_start_up was also run and set 0x00800782
@********************************************************************************************************
	tloadr		r0, RETENTION_I                @0x00800782
	tloadrb 	r3, [r0]

	tcmp		r3, #0
	/*if (ana_reg_0x3d&0x01)==0x00 retention data initiate after waking up from deep*/
	tjeq		MULTI_ADDRESS_END

	tj			COPY_DATA                   @deep wakeup with retention
MULTI_ADDRESS_END:

@********************************************************************************************************
@                                    ROM DATA INITIALIZATION
@********************************************************************************************************
	tmov		r0, #0							@r0 = 0
	tloadr		r1, ROM_DATA_I + 8				@r1 = _start_bss_
	tloadr		r2, ROM_DATA_I + 12				@r2 = _end_bss_
ZERO_ROM_BSS_BEGIN:
	tcmp		r1, r2
	tjge		ZERO_ROM_BSS_END				@r1>=r2 jump to ZERO_BSS_END
	tstorer		r0, [r1, #0]					@*(unsigned int*)(_start_bss_)=r0=0
	tadd    	r1, #4							@r1 = r1 + 4
	tj			ZERO_ROM_BSS_BEGIN				@jump to ZERO_BSS_BEGIN
ZERO_ROM_BSS_END:

COPY_ROM_DATA:
	tloadr		r1, ROM_DATA_I+16				@ r1 = _dstored_
	tloadr		r2, ROM_DATA_I+0				@ r2 = _start_data_
	tloadr		r3, ROM_DATA_I+4				@ r3 = _end_data_
COPY_ROM_DATA_BEGIN:
	tcmp		r2, r3							@
	tjge		COPY_ROM_DATA_END				@ r2>=r3 jump to COPY_DATA_END
	tloadr		r0, [r1, #0]					@ r0 = *(unsigned int*)(_dstored_)
	tstorer 	r0, [r2, #0]					@ *(unsigned int*)(_start_data_) = r0
	tadd    	r1, #4							@ r1 = r1 + 4
	tadd		r2, #4							@ r2 = r2 + 4
	tj			COPY_ROM_DATA_BEGIN				@ jump to COPY_DATA_BEGIN
COPY_ROM_DATA_END:

#if USE_ROM_LIB_A1 || USE_ROM_LIB_A3 || USE_ROM_LIB_A4
	tloadr		r0, RETENTION_I + 4				@ bug fix. Only for Robin A1, A3
	tmovs		r1, #2							@ bug fix. Only for Robin A1, A3
	tstorerb 	r1, [r0]						@ bug fix. Only for Robin A1, A3
#endif

@********************************************************************************************************
@                                    RETENTION DATA INITIALIZATION
@********************************************************************************************************
COPY_RET_DATA:
	tloadr		r1, DATA_I					@ r1 = _rstored_
	tloadr		r2, DATA_I+4				@ r2 = _retention_data_start_
	tloadr		r3, DATA_I+8				@ r3 = _retention_data_end_
COPY_RET_DATA_BEGIN:
	tcmp		r2, r3						@
	tjge		COPY_RET_DATA_END			@ r2>=r3 jump to COPY_RET_DATA_END
	tloadr		r0, [r1, #0]				@ r0 = *(unsigned int*)(_rstored_)
	tstorer 	r0, [r2, #0]				@ *(unsigned int*)(_retention_data_start_) = r0
	tadd    	r1, #4						@ r1 = r1 + 4
	tadd		r2, #4						@ r2 = r2 + 4
	tj			COPY_RET_DATA_BEGIN			@ jump to COPY_RET_DATA_BEGIN
COPY_RET_DATA_END:

@********************************************************************************************************
@                                    DATA INITIALIZATION
@********************************************************************************************************
COPY_DATA:
	tloadr		r1, DATA_I+12				@ r1 = _dstored_
	tloadr		r2, DATA_I+16				@ r2 = _start_data_
	tloadr		r3, DATA_I+20				@ r3 = _end_data_
COPY_DATA_BEGIN:
	tcmp		r2, r3						@
	tjge		COPY_DATA_END				@ r2>=r3 jump to COPY_DATA_END
	tloadr		r0, [r1, #0]				@ r0 = *(unsigned int*)(_dstored_)
	tstorer 	r0, [r2, #0]				@ *(unsigned int*)(_start_data_) = r0
	tadd    	r1, #4						@ r1 = r1 + 4
	tadd		r2, #4						@ r2 = r2 + 4
	tj			COPY_DATA_BEGIN				@ jump to COPY_DATA_BEGIN
COPY_DATA_END:

#if FLASH_SDK_BLE_STACK_EN
@********************************************************************************************************
@                              		 FILL STACK WITH 0xFF
@********************************************************************************************************
	tloadr		r0, FLL_D						@r0 = 0xffffffff
	tloadr		r1, FLL_D+4						@r1 = _start_data_
	tloadr		r2, FLL_D+8						@r2 = 0x850000

FLL_STK:
	tcmp		r1, r2							@
	tjge		FLL_STK_END						@r1>=r2 jump to FLL_STK_END
	tstorer 	r0, [r1, #0]					@*(unsigned int*)(_start_data_)=0xffffffff
	tadd    	r1, #4							@r1 = r1+4
	tj			FLL_STK							@jump to FLL_STK
FLL_STK_END:
#endif

ENTER_MAIN:
	tjl	main
END:
    tj	END

	.balign	4
DAT0:
	.word	0x12			    		@0		IRQ
	.word	0x13			    		@4		SVC
STACK_I:
	.word	irq_stk_end					@8
    .word	stk_end		    			@12  	stack end

BSS_I:
	.word	(_start_bss_)               @0
	.word	(_end_bss_)                 @4

CACHE_TAG_I:
	.word	(0x80060c)                  @0
	.word	_ramcode_size_div_256_    	@4
	.word	_ramcode_size_align_256_    @8		To prevent errors.

IC_TAG_I:
	.word	_ictag_start_               @28		IC tag start
	.word	_ictag_end_	            	@32		IC tag end

DATA_I:	
	.word   (_rstored_)                 @0
	.word   (_retention_data_start_)    @4
    .word   (_retention_data_end_)      @8
	.word	_dstored_					@12
	.word	_start_data_				@16
	.word	_end_data_					@20

ROM_DATA_I:
	.word	rom__start_data_			@0
	.word	rom__end_data_				@4
	.word	rom__start_bss_				@8
	.word	rom__end_bss_				@12
	.word	rom__dstored_				@16

RETENTION_I:
	.word	(0x00800782)                @0
	.word	(0x00841a3a)                @4

FLL_D:
	.word	0xffffffff                	@0
	.word	(stk_start)    				@4
    .word	(irq_stk_end)		    	@8  	stack end

__irq:
	tpush		{r14}					@push R14/LR register
	tpush		{r0-r7} 				@push r0~r7 into stack
	tmrss		r0						@save cpsr to r0
	tmov		r1, r8					@r8~r12 cannot use the way like {r0~r7} to push into stack
	tmov		r2, r9					@must move r8~r12 into r1~r5 to push
	tmov		r3, r10
	tmov		r4, r11
	tmov		r5, r12
	tpush		{r0-r5}
	tjl 		irq_handler 			@jump to irq_handler

	tpop		{r0-r5} 				@pop r8~r12
	tmov		r8, r1
	tmov		r9, r2
	tmov		r10,r3
	tmov		r11,r4
	tmov		r12,r5
	tmssr		r0						@return r0 to cpsr
	tpop		{r0-r7} 				@pop r0~r7
	treti		{r15}					@return to pc


ASMEND:

	.section .bss
	.align 4
	.end
#endif
