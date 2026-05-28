#ifndef __DRIVERS_H
#define __DRIVERS_H

#include "devices.h"

#ifdef USE_GPIO_DRIVER
	#include "drv_gpio.h"
#endif

#ifdef USE_UART_DRIVER
	#include "drv_uart.h"
#endif 

#ifdef USE_SPI_DRIVER
	#include "drv_spi.h"
#endif 

#ifdef USE_I2C_DRIVER
	#include "drv_i2c.h"
#endif 

#ifdef USE_TIMER_DRIVER
	#include "drv_timer.h"
	#define USE_SYSTICK_MODULE		(1)
	#define USE_GENERAL_MODULE		(1)
#endif 

#ifdef USE_PWM_DRIVER
	#include "drv_pwm.h"
#endif 

#ifdef USE_RTC_DRIVER
	#include "drv_rtc.h"
#endif 

#ifdef USE_ADC_DRIVER
	#include "drv_adc.h"
#endif 

#ifdef USE_DAC_DRIVER
	#include "drv_dac.h"
#endif 

#ifdef USE_CAN_DRIVER
	#include "drv_can.h"
#endif 

#endif /* __DRIVERS_H */
