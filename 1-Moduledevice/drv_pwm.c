#include "devices.h"
#include "./drv-config/timer_config.h"
#include "errmo.h"
#include "Libs.h"
#include "tim.h"
#include "stm32f4xx_hal.h"

static int PWMDrvInit(PWMDevice *ptdev);
static int PWMDrvState(PWMDevice *ptdev);
static int PWMDrvStop(PWMDevice *ptdev);
static int PWMDrvControl(PWMDevice *ptdev,unsigned int cmd,unsigned int fig);

static PWMDevice gPWMdevice[] = {
	TIM1PWM1,TIM3PWM3,TIM8PWM1,TIM8PWM2,TIM8PWM3,TIM8PWM4
};

void PWMDeviceCreate(void)
{
	unsigned int Num = sizeof(gPWMdevice) / sizeof(PWMDevice);
	for(unsigned int i = 0; i< Num; i++)
		PWMDeviceInsert(&gPWMdevice[i]);
}

static int PWMDrvInit(PWMDevice *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	return ESUCCESS;
}
static int PWMDrvState(PWMDevice *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->status == 1) return ESUCCESS;
	
	TIM_HandleTypeDef *htim = NULL;
	
	if(ptdev->prot == TIM1)
	{
		htim = &htim1;
	}
	else if(ptdev->prot == TIM3)
	{
		htim = &htim3;
	}
	else if(ptdev->prot == TIM8)
	{
		htim = &htim8;
	}
	unsigned int channel = (ptdev->channel - 1) * 4;
	HAL_StatusTypeDef status = HAL_TIM_PWM_Start(htim,channel);
	if(status != HAL_OK) return -EIO;
	ptdev->status = 1 ;
	
	return ESUCCESS;
}
static int PWMDrvStop(PWMDevice *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->status == 0) return ESUCCESS;
	
	TIM_HandleTypeDef *htim = NULL;
	
	if(ptdev->prot == TIM1)
	{
		htim = &htim1;
	}
	else if(ptdev->prot == TIM3)
	{
		htim = &htim3;
	}
	else if(ptdev->prot == TIM8)
	{
		htim = &htim8;
	}
	unsigned int channel = (ptdev->channel - 1) * 4;
	HAL_StatusTypeDef status = HAL_TIM_PWM_Stop(htim,channel);
	if(status != HAL_OK) return -EIO;
	ptdev->status = 0 ;
	
	return ESUCCESS;
}
static int PWMDrvControl(PWMDevice *ptdev,unsigned int cmd,unsigned int fig)
{
	if(ptdev == NULL) return -EINVAL;
	TIM_HandleTypeDef *htim = NULL;
	unsigned int freq = 0;
	if(ptdev->prot == TIM1)
	{
		htim = &htim1;
		freq = HAL_RCC_GetPCLK2Freq() * 2;
	}
	else if(ptdev->prot == TIM3)
	{
		htim = &htim3;
		freq = HAL_RCC_GetPCLK1Freq() * 2;
	}
	else if(ptdev->prot == TIM8)
	{
		htim = &htim8;
		freq = HAL_RCC_GetPCLK2Freq() * 2;
	}
	if(htim == NULL) return -EIO;
	freq = freq / 1000000;
	switch(cmd)
	{
		case SET_PRESCALER_VALUE :
		{
			__HAL_TIM_SET_PRESCALER(htim,fig);
			break;
		}
		case SET_CLKDIV_VALUE :
		{
			if(fig == 1)
			{
				__HAL_TIM_SET_CLOCKDIVISION(htim,TIM_CLOCKDIVISION_DIV1);				
			}
			else if(fig == 2)
			{
				__HAL_TIM_SET_CLOCKDIVISION(htim,TIM_CLOCKDIVISION_DIV2);				
			}
			else if(fig == 4)
			{
				__HAL_TIM_SET_CLOCKDIVISION(htim,TIM_CLOCKDIVISION_DIV4);				
			}
			break;
		}
		case SET_PREIOD_VALUE :
		{
			unsigned int preiod = fig * freq / 1000;
			unsigned int prescaler = preiod / 65536 + 1;
			preiod = preiod / prescaler;
			
			__HAL_TIM_SET_PRESCALER(htim,prescaler-1);
			__HAL_TIM_SET_AUTORELOAD(htim,preiod-1);
			break;
		}
		case SET_PULSE_VALUE :
		{
			unsigned int preiod = (htim->Instance->ARR + 1) * (htim->Instance->PSC + 1) / freq;
			unsigned int pulse = fig / 1000 *(htim->Instance->ARR + 1) / preiod;
			unsigned int channel = (ptdev->channel - 1) * 4;
			__HAL_TIM_SET_COMPARE(htim,channel,pulse-1);
			break;;
		}
		default : break;
	}
	return ESUCCESS; 	
}

