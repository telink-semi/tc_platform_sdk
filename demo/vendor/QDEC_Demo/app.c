/********************************************************************************************************
 * @file    app.c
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

/**
 * Ateention:
 *  QDEC_CHA and QDEC_PAD_CHA must be configured to the same pin.
 *  QDEC_CHB and QDEC_PAD_CHB must be configured to the same pin.
 */ 
#if defined(MCU_CORE_TC122X)||defined(MCU_CORE_TC123X)
#define QDEC_CHA 	GPIO_PA6
#define QDEC_CHB 	GPIO_PA7
#define QDEC_PAD_CHA 	PA6A
#define QDEC_PAD_CHB 	PA7B
#else
#define QDEC_CHA 	GPIO_PB6
#define QDEC_CHB 	GPIO_PB7
#define QDEC_PAD_CHA 	PB6A
#define QDEC_PAD_CHB 	PB7B
#endif

volatile signed int total_count;
volatile signed char qdec_count = 0;
volatile unsigned int pol = 0x100;

void user_init(void)
{
	gpio_set_func(QDEC_CHA, AS_GPIO);
	gpio_set_output_en(QDEC_CHA,0);
	gpio_set_input_en(QDEC_CHA,1);

	gpio_set_func(QDEC_CHB, AS_GPIO);
	gpio_set_output_en(QDEC_CHB,0);
	gpio_set_input_en(QDEC_CHB,1);

	gpio_setup_up_down_resistor(QDEC_CHA, PM_PIN_PULLUP_10K);
	gpio_setup_up_down_resistor(QDEC_CHB, PM_PIN_PULLUP_10K);

	qdec_clk_en();
	qdec_set_mode(DOUBLE_ACCURACY_MODE);

	qdec_set_pin(QDEC_PAD_CHA,QDEC_PAD_CHB);

	qdec_set_debouncing(1);   //set debouncing
}

void main_loop (void)
{
	qdec_count = qdec_get_count_value();
	if((qdec_count >> 7) == 0x01)
	   total_count -= (pol-qdec_count);
	else
	   total_count += qdec_count;
	printf(" total_count: %d \t", total_count);
	printf(" qdec_count: %d \r\n", qdec_count);
	sleep_ms(1000);
}



