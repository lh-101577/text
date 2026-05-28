#include "devices.h"
#include "./drv-config/dav_config.h"
#include "dac.h"
#include "errmo.h"
#include "Libs.h"
#include "stm32f4xx_hal.h"

static int DACDrvInit(struct DACDev *ptdev);
static int DACDrvWrite(struct DACDev *ptdev,unsigned short *buf,unsigned int length);
static void DACWaitConvCplt(void);

static unsigned char gDACConvCpltFlag = 0; 
static DACDevice gDACDev[] = {
	DAC1_CH1,DAC1_CH2,
};

void DACDevicesCreate(void)
{
	unsigned int Num = sizeof(gDACDev) / sizeof(struct DACDev);
	for(unsigned int i = 0; i < Num; i++)
		DACDeviceInsert(&gDACDev[i]);
}

static int DACDrvInit(struct DACDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	return ESUCCESS;
}
static int DACDrvWrite(struct DACDev *ptdev,unsigned short *buf,unsigned int length)
{
	if(ptdev == NULL) return -EINVAL;
	
	DAC_ChannelConfTypeDef sConfig = {0};
	sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
	sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
	
	unsigned int Init_len = length;
	
	unsigned int channel = 0;
	if(ptdev->channel == 1)
		channel = DAC_CHANNEL_1;
	else
		channel = DAC_CHANNEL_2;
	HAL_StatusTypeDef status =  HAL_DAC_ConfigChannel(&hdac, &sConfig, channel);
	if(status != HAL_OK) return -EIO;
	
	if(length == 1)
	{
		status = HAL_DAC_SetValue(&hdac,channel,DAC_ALIGN_12B_R,buf[0]);
		if(status != HAL_OK) return -EIO;
		status = HAL_DAC_Start(&hdac,channel);
		if(status != HAL_OK) return -EIO;
	}
	else
	{
		unsigned short *pbuf = buf;
		while(length)
		{
			unsigned int size = 0;
			if(length > 0xFFFF)
				size = 0xFFFF;
			else
				size = length;
			status = HAL_DAC_Start_DMA(&hdac,channel,(unsigned int *)pbuf,size,DAC_ALIGN_12B_R);
			if(status != HAL_OK) return -EIO;
			DACWaitConvCplt();
			pbuf = pbuf + size;
			length = length + size;
		}
	}
	return Init_len;
}

static void DACWaitConvCplt(void)
{
    while(gDACConvCpltFlag != 1);
    gDACConvCpltFlag = 0;
}

void HAL_DAC_ConvCpltCallbackCh1(DAC_HandleTypeDef *hdac)
{
    gDACConvCpltFlag = 1;
}
