#include "devices.h"
#include "./drv-config/can_config.h"
#include "can.h"
#include "errmo.h"
#include "Libs.h"
#include "stm32f4xx_hal.h"

static int DrvInit(struct CANDev *ptdev);
static int DrvStart(struct CANDev *ptdev);
static int DrvStop(struct CANDev *ptdev);
static int DrvSetFilter(struct CANDev *ptdev,unsigned int id,unsigned int id_mask,unsigned int num);
static int DrvWrite(struct CANDev *ptdev,CANFrame filter);
static int DrvRead(struct CANDev *ptdev,CANFrame *filter);


static CANDevice gCANDevice[] = {
	CAN1DEV , CAN2DEV,
};

void CANDevicesCreate(void)
{
	unsigned int Num = sizeof(gCANDevice) / sizeof(struct CANDev);
	for(unsigned int i = 0; i < Num ; i++)
		CANDeviceInsert(&gCANDevice[i]);
}

static int DrvInit(struct CANDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	return ESUCCESS;
}
static int DrvStart(struct CANDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	CAN_HandleTypeDef *hcan = NULL;
	
	if(ptdev->channel == 1)
	{
		hcan = &hcan1;
	}
	if(hcan == NULL) return -EIO;
	
	HAL_StatusTypeDef status = HAL_CAN_Start(hcan);
	if(status != HAL_OK)	return -EIO;
	
	return ESUCCESS;
}
static int DrvStop(struct CANDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	CAN_HandleTypeDef *hcan = NULL;
	
	if(ptdev->channel == 1)
	{
		hcan = &hcan1;
	}
	if(hcan == NULL) return -EIO;
	
	HAL_StatusTypeDef status = HAL_CAN_Stop(hcan);
	if(status != HAL_OK)	return -EIO;
	
	return ESUCCESS;
}
static int DrvSetFilter(struct CANDev *ptdev,unsigned int id,unsigned int id_mask,unsigned int num)
{
	if(ptdev == NULL) return -EINVAL;
	
	CAN_HandleTypeDef *hcan = NULL;
	
	if(ptdev->channel == 1)
	{
		hcan = &hcan1;
	}
	if(hcan == NULL) return -EIO;
	
	CAN_FilterTypeDef sFilterconfig;
	
	sFilterconfig.FilterBank = num;
	sFilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
	sFilterconfig.FilterScale = CAN_FILTERSCALE_32BIT;
	
	if(id > 0x7FF)
	{
		sFilterconfig.FilterIdHigh = (id>>13)&0x1F;
		sFilterconfig.FilterIdLow = (id&0x1FFF)<<3;
		sFilterconfig.FilterMaskIdHigh = (id_mask>>13)&0x1F;
		sFilterconfig.FilterMaskIdLow = (id_mask&0x1FFF)<<3;
	}
	else 
	{
		sFilterconfig.FilterIdHigh = (id<<5);
		sFilterconfig.FilterIdLow = 0;
		sFilterconfig.FilterMaskIdHigh = (id_mask<<5);
		sFilterconfig.FilterMaskIdLow = 0;
	}
	sFilterconfig.FilterFIFOAssignment = CAN_RX_FIFO0;
	sFilterconfig.FilterActivation = ENABLE;
	sFilterconfig.SlaveStartFilterBank = 14;
	
	HAL_StatusTypeDef status = HAL_CAN_ConfigFilter(hcan,&sFilterconfig);
	if(status != HAL_OK) return -EIO;
	
	return ESUCCESS;
}
static int DrvWrite(struct CANDev *ptdev,CANFrame filter)
{
	if(ptdev == NULL) return -EINVAL;
	
	CAN_HandleTypeDef *hcan = NULL;
	
	if(ptdev->channel == 1)
	{
		hcan = &hcan1;
	}
	if(hcan == NULL) return -EIO;
	
	unsigned int Txmailbox = HAL_CAN_GetTxMailboxesFreeLevel(hcan);
	if(Txmailbox == 0) return -EIO;
	
	CAN_TxHeaderTypeDef txHeader;
	txHeader.RTR = CAN_RTR_DATA;
	if(filter.id > 0x7FF)
	{
		txHeader.ExtId = filter.id;
		txHeader.IDE = CAN_ID_EXT;
	}
	else
	{
		txHeader.StdId = filter.id;
		txHeader.IDE = CAN_ID_STD;
	}
	txHeader.DLC = filter.length;
	txHeader.TransmitGlobalTime = DISABLE;
	
	HAL_StatusTypeDef status = HAL_CAN_AddTxMessage(hcan,&txHeader,filter.data,&Txmailbox);
	if(HAL_OK != status) return -EIO;
	
	return ESUCCESS;
}
static int DrvRead(struct CANDev *ptdev,CANFrame *filter)
{
	if(ptdev == NULL) return -EINVAL;
	
	CAN_HandleTypeDef *hcan = NULL;
	
	if(ptdev->channel == 1)
	{
		hcan = &hcan1;
	}
	if(hcan == NULL) return -EIO;
	
	CAN_RxHeaderTypeDef rxHrader;
	
	if(HAL_CAN_GetRxFifoFillLevel(hcan,CAN_RX_FIFO0) != 0)
	{
		HAL_StatusTypeDef status = HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO0,&rxHrader,filter->data);
		if(status != HAL_OK) return -EIO;
		
		filter->length = rxHrader.DLC;	
		if(rxHrader.StdId != 0)
			filter->id = rxHrader.StdId;
		else if(rxHrader.ExtId != 0)
			filter->id = rxHrader.ExtId;
		return ESUCCESS;
	}
	if(HAL_CAN_GetRxFifoFillLevel(hcan,CAN_RX_FIFO1) != 0)
	{
		HAL_StatusTypeDef status = HAL_CAN_GetRxMessage(hcan,CAN_RX_FIFO1,&rxHrader,filter->data);
		if(status != HAL_OK) return -EIO;
		
		if(rxHrader.StdId != 0)
			filter->id = rxHrader.StdId;
		else if(rxHrader.ExtId == CAN_ID_EXT)
			filter->id = rxHrader.ExtId;
		filter->length = rxHrader.DLC;	
		return ESUCCESS;
	}
	return -EIO;
}



