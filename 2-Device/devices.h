#ifndef __DEVICES_H
#define __DEVICES_H

#include "config.h"

#if USE_GPIO_DEVICE
	#include "dve_gpio.h"
	#define USE_GPIO_DRIVER
#endif 

#if USE_UART_DEVICE
	#include "dev_uart.h"
	#define USE_UART_DRIVER
#endif 

#if USE_SPI_DEVICE
	#include "dev_spi.h"
	#define USE_SPI_DRIVER
#endif 

#if USE_I2C_DEVICE
	#include "dev_i2c.h"
	#define USE_I2C_DRIVER
#endif 

#if USE_SPI_DEVICE
	#include "dev_spi.h"
	#define USE_SPI_DRIVER
#endif 

#if USE_TIMER_DEVICE
	#include "dev_timer.h"
	#define USE_TIMER_DRIVER
#endif

#if USE_PWM_DEVICE
	#include "dev_pwm.h"
	#define USE_PWM_DRIVER
#endif 

#if USE_RTC_DEVICE
	#include "dev_rtc.h"
	#define USE_RTC_DRIVER
#endif 

#if USE_ADC_DEVICE
	#include "dev_adc.h"
	#define USE_ADC_DRIVER
#endif 

#if USE_DAC_DEVICE
	#include "dev_dac.h"
	#define USE_DAC_DRIVER
#endif 

#if USE_CAN_DEVICE
	#include "dev_can.h"
	#define USE_CAN_DRIVER
#endif 

#if USE_W25Q_MODULE
	#include "./W25qx/dev_w25qx.h"
#endif 

#if USE_DISPLAY_MODULE
    #include "./display/dev_display.h"
#endif

#if USE_AT24C02_MODULE
    #include "./AT24C/dev_at24c.h"
#endif

#if USE_DELAY_LIB
    #include "./delay/delay.h"
#endif

#if USE_FONT_LIB
    #include "./font/font.h"
#endif

#if USE_MOTOR_MODULE
    #include "./Motor/dev_motor.h"
#endif

#if USE_SERVO_MODULE
    #include "./servo/dev_servo.h"
#endif

#if USE_IRDA_MODULE
    #include "./irda/dev_dis_irda.h"
#endif

#if USE_DHT11_MODULE
    #include "./dht11/dev_dis_dht11.h"
#endif

#if USE_ULTRA_MODULE
    #include "./ultra/dev_dis_ultra.h"
#endif

#if USE_WIFIBT_MODULE
    #include "./wifibt/dev_dis_wifibt.h"
#endif


#endif /* __DEVICES_H */
