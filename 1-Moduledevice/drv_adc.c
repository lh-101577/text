#include "devices.h"
#include "./drv-config/adc_config.h"
#include "adc.h"
#include "errmo.h"
#include "Libs.h"
#include "stm32f4xx_hal.h"

static int ADCDrvInit(struct ADCDev *ptdev);
static int ADCDrvStart(struct ADCDev *ptdev);
static int ADCDrvStop(struct ADCDev *ptdev);
static int ADCDrvRead(struct ADCDev *ptdev,unsigned short *buf,unsigned int length);

static ADCDevice gADCDevice[] = {
	ADC1_IN10,ADC1_IN11,
};

void ADCDevicesCreate(void)
{
	unsigned int Num = sizeof(gADCDevice) / sizeof(struct ADCDev);
	for(unsigned int i = 0; i < Num; i++)
		ADCDeviceInsert(&gADCDevice[i]);
}
static int ADCDrvInit(struct ADCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	return ESUCCESS;
}
static int ADCDrvStart(struct ADCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	ADC_HandleTypeDef *hadc = NULL;
	if(ptdev->port == ADC1)
	{
		hadc = &hadc1;
	}
	if(hadc == NULL) return -EIO;
	if(hadc != NULL)
	{
		HAL_StatusTypeDef status = HAL_ADC_Start(hadc);
		if(status != HAL_OK) return -EIO;
	}
	
	return ESUCCESS;
}
static int ADCDrvStop(struct ADCDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	ADC_HandleTypeDef *hadc = NULL;
	if(ptdev->port == ADC1)
	{
		hadc = &hadc1;
	}
	if(hadc == NULL) return -EIO;
	if(hadc != NULL)
	{
		HAL_StatusTypeDef status = HAL_ADC_Stop(hadc);
		if(status != HAL_OK) return -EIO;
	}
	
	return ESUCCESS;
}
static int ADCDrvRead(struct ADCDev *ptdev,unsigned short *buf,unsigned int length)
{
	if(ptdev == NULL) return -EINVAL;
	ADC_HandleTypeDef *hadc = NULL;
	if(ptdev->port == ADC1)
	{
		hadc = &hadc1;
	}
	if(hadc == NULL) return -EIO;

	ADC_ChannelConfTypeDef config = {0};
	config.Rank = 1;
	config.SamplingTime = ADC_SAMPLETIME_3CYCLES;
	config.Channel = ptdev->channel;
	
	HAL_StatusTypeDef status = HAL_ADC_ConfigChannel(hadc,&config);
	if(status != HAL_OK) return -EIO;
	
	int ret = ADCDrvStart(ptdev);
	if(ret != ESUCCESS) return -EIO;
	
	for(unsigned int i = 0; i < length; i++)
	{
		status = HAL_ADC_PollForConversion(hadc,100);
		if(status != HAL_OK) return -EIO;
		
		buf[i] = HAL_ADC_GetValue(hadc);
	}
	
	ret = ADCDrvStart(ptdev);
	if(ret != ESUCCESS) return -EIO;
	
	return length;
}

