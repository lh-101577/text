#include "dve_gpio.h"
#include "./drv-config/gpio_config.h"
#include "errmo.h"
#include "Libs.h"
#include "stm32f4xx_hal.h"
#include <string.h>

static int GPIO_Init(struct Device *Pdev);
static int GPIO_Write(struct Device *Pdev,unsigned char stauts);
static int GPIO_Read(struct Device *Pdev);

static GPIODevice gGPIOdevice[] = {
	PB1,PB5,
	PC2,PC3,PC4,PC5,
	PD6,PD7,
	PF6,PF7,PF8,
	PE2,PE3,PE4,PE5,
	PG6,PG7,PG8,PG9,PG11,PG12,PG13,PG14,
	W25QCS,LCDCS,LCDDCX,LCDRST,LCDBACK,
	D1,D2,D3,D4,K1,K2,K3,K4
};

EXTI_HandleTypeDef gExtiSpeed1 = {
	.Line = EXTI_LINE_1,
	.PendingCallback = NULL,
};

EXTI_HandleTypeDef gExtiSpeed2 = {
	.Line = EXTI_LINE_2,
	.PendingCallback = NULL,
};
EXTI_HandleTypeDef gExtiSpeed3 = {
	.Line = EXTI_LINE_3,
	.PendingCallback = NULL,
};
EXTI_HandleTypeDef gExtiSpeed4 = {
	.Line = EXTI_LINE_4,
	.PendingCallback = NULL,
};
EXTI_HandleTypeDef gExtiSpeed5 = {
	.Line = EXTI_LINE_5,
	.PendingCallback = NULL,
};


void GPIO_Device(void)
{
	unsigned int num = sizeof(gGPIOdevice) / sizeof(struct Device);
	for(unsigned int i = 0; i < num;i++)
		IODeviceInt(&gGPIOdevice[i]);
}

static int GPIO_Init(struct Device *Pdev)
{
	if(Pdev == NULL) return -EIO;
	
	EXTI_ConfigTypeDef gConifg = {
		.Mode = EXTI_MODE_INTERRUPT,
		.Trigger = EXTI_TRIGGER_RISING_FALLING,
	};
	
	if(strstr(Pdev->name,"PB1"))
	{
		gExtiSpeed1.PendingCallback = Pdev->IrqHandler;
		
		gConifg.Line = EXTI_LINE_1;
		gConifg.GPIOSel = EXTI_GPIOB;
		
		HAL_StatusTypeDef status = HAL_EXTI_SetConfigLine(&gExtiSpeed1,&gConifg);
		if(status != HAL_OK) return -EIO;
	}
	else if(strstr(Pdev->name,"PE2"))
	{
		gExtiSpeed2.PendingCallback = Pdev->IrqHandler;
		
		gConifg.Line = EXTI_LINE_2;
		gConifg.GPIOSel = EXTI_GPIOE;
		
		HAL_StatusTypeDef status = HAL_EXTI_SetConfigLine(&gExtiSpeed2,&gConifg);
		if(status != HAL_OK) return -EIO;
	}
	else if(strstr(Pdev->name,"PE3"))
	{
		gExtiSpeed3.PendingCallback = Pdev->IrqHandler;
		
		gConifg.Line = EXTI_LINE_3;
		gConifg.GPIOSel = EXTI_GPIOE;
		
		HAL_StatusTypeDef status = HAL_EXTI_SetConfigLine(&gExtiSpeed3,&gConifg);
		if(status != HAL_OK) return -EIO;
	}
	else if(strstr(Pdev->name,"PE4"))
	{
		gExtiSpeed4.PendingCallback = Pdev->IrqHandler;
		
		gConifg.Line = EXTI_LINE_4;
		gConifg.GPIOSel = EXTI_GPIOE;
		
		HAL_StatusTypeDef status = HAL_EXTI_SetConfigLine(&gExtiSpeed4,&gConifg);
		if(status != HAL_OK) return -EIO;
	}
	else if(strstr(Pdev->name,"PE5"))
	{
		gExtiSpeed5.PendingCallback = Pdev->IrqHandler;
		
		gConifg.Line = EXTI_LINE_5;
		gConifg.GPIOSel = EXTI_GPIOE;
		
		HAL_StatusTypeDef status = HAL_EXTI_SetConfigLine(&gExtiSpeed5,&gConifg);
		if(status != HAL_OK) return -EIO;
	}
	return ESUCCESS ;
}
static int GPIO_Write(struct Device *Pdev,unsigned char stauts)
{
	if(Pdev == NULL)	return -EINVAL;
	if(stauts != 0 && stauts != 1)
		return -1;
	HAL_GPIO_WritePin(Pdev->PORT,Pdev->Pin,stauts);
	Pdev->value = stauts;
	return ESUCCESS;		


}
static int GPIO_Read(struct Device *Pdev)
{
	if(Pdev == NULL) return -EINVAL;
	Pdev->value = HAL_GPIO_ReadPin(Pdev->PORT,Pdev->Pin);
	return ESUCCESS;
}




