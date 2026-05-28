#include "devices.h"
#include "./gpio-config/gpio_config.h"
#include "errmo.h"
#include "stm32f4xx_hal.h"

static int LED_Init(struct Device *Pdev);
static int LED_Write(struct Device *Pdev,unsigned char stauts);
static int LED_Read(struct Device *Pdev);

static GPIODevice gIOdevice[] = {
	D1,D2,D3,D4
};


void LEDDevice(void)
{
	unsigned int num = sizeof(gIOdevice) / sizeof(struct Device);
	for(unsigned int i = 0; i < num;i++)
		IODeviceInt(&gIOdevice[i]);
}

static int LED_Init(struct Device *Pdev)
{
	if(Pdev != NULL)
		return -EINVAL;
	return ESUCCESS ;
}
static int LED_Write(struct Device *Pdev,unsigned char stauts)
{
	if(Pdev == NULL)	return -EINVAL;
	if(stauts != 0 && stauts != 1)
		return -1;
	HAL_GPIO_WritePin(Pdev->PORT,Pdev->Pin,stauts);
	return ESUCCESS;		


}
static int LED_Read(struct Device *Pdev)
{
	if(Pdev != NULL)
	{
		int ret = HAL_GPIO_ReadPin(Pdev->PORT,Pdev->Pin);
		return ret;
	}
	return -EINVAL;
}


