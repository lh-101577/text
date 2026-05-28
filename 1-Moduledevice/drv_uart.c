#include "devices.h"
#include "./drv-config/uart_config.h"
#include "./ring_buffer/ring_buffer.h"
#include "stm32f4xx_hal.h"
#include "usart.h"
#include "errmo.h"



static int UART_Init(struct UartDev *Ptdev);
static int UART_Write(struct UartDev *Ptdev,unsigned char* const buf,unsigned int lenght );
static int UART_Read(struct UartDev *Ptdev,unsigned char* buf,unsigned int lenght );

static RingBuffer *gReceiveUART1 = NULL;
static volatile unsigned char RxUART1 = 0;
static volatile unsigned char RxUART3 = 0;
static volatile unsigned char gUartTxCpltFlat = 0;

static volatile unsigned char gUsart1TxCpltFlag = 0;
static volatile unsigned char gUsart3TxCpltFlag = 0;

static void USART1DrvWaitTxCplt(void);
static void USART3DrvWaitTxCplt(void);

static void (*gTxIrqHandler[6])(void *arg);
static void (*gRxIrqHandler[6])(void *arg);

static UARTDEVICE gUartDevice[] = {
	DgbUart,UART3DEV,
};
void USRTDevicesCreate(void)
{
	unsigned int num = sizeof(gUartDevice) / sizeof(struct UartDev);
	for(unsigned int i = 0; i < num;i++)
		UartDeviceInsert(&gUartDevice[i]);
}



static int UART_Init(struct UartDev *Ptdev)
{
	switch(Ptdev->channel)
	{
		case 1 :
		{
			gReceiveUART1 = RingBufferNew(sizeof(unsigned char)*256);
			if(gReceiveUART1 == NULL) return -ENOANO;
			HAL_StatusTypeDef status = HAL_UART_Receive_IT(&huart1,(unsigned char*)&RxUART1,1);
			if(status != HAL_OK) return -EIO;
			break;
		}
		case 2 :
		{
			break;
		}
		case 3 :
		{
			HAL_StatusTypeDef status = HAL_UART_Receive_IT(&huart3,(unsigned char*)&RxUART3,1);
			if(status != HAL_OK) return -EIO;
			break;
		}
		case 4 :
		{
			break;
		}
		case 5 :
		{
			break;
		}
		case 6 :
		{
			break;
		}
		default :break;
	}
    gTxIrqHandler[Ptdev->channel - 1] = Ptdev->TxIrqHandler;
    gRxIrqHandler[Ptdev->channel - 1] = Ptdev->RxIrqHandler;
	return ESUCCESS;
}
static int UART_Write(struct UartDev *Ptdev,unsigned char* const buf,unsigned int lenght )
{
	switch(Ptdev->channel)
	{
		case 1 :
		{
			unsigned int ret = HAL_UART_Transmit_IT(&huart1,buf,lenght);
			if(HAL_OK != ret) return -EIO;
			USART1DrvWaitTxCplt();
			break;
		}
		case 2 :
		{
			break;
		}
		case 3 :
		{
			unsigned int ret = HAL_UART_Transmit_IT(&huart3,buf,lenght);
			if(HAL_OK != ret) return -EIO;
			USART3DrvWaitTxCplt();
			break;
		}
		case 4 :
		{
			break;
		}
		case 5 :
		{
			break;
		}
		case 6 :
		{
			break;
		}
		default :break;
	}
	return lenght;
}
static int UART_Read(struct UartDev *Ptdev,unsigned char* buf,unsigned int lenght )
{
	switch(Ptdev->channel)
	{
		case 1 :
		{
			if(gReceiveUART1 != NULL)
			{
				int ret = gReceiveUART1->Read(gReceiveUART1,buf,lenght);
				if(ret != lenght) return ret;
			}
			break;
		}
		case 2 :
		{
			break;
		}
		case 3 :
		{
			break;
		}
		case 4 :
		{
			break;
		}
		case 5 :
		{
			break;
		}
		case 6 :
		{
			break;
		}
		default :break;
	}
	return lenght;

}

static void USART1DrvWaitTxCplt(void)
{
    while(gUsart1TxCpltFlag != 1);
    gUsart1TxCpltFlag = 0;
}

static void USART3DrvWaitTxCplt(void)
{
    while(gUsart3TxCpltFlag != 1);
    gUsart3TxCpltFlag = 0;
}


void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	void (*TxIrqHandler)(void *arg);
	
	TxIrqHandler = NULL;
	
    if(huart->Instance == USART1)
    {
        gUsart1TxCpltFlag = 1;
		TxIrqHandler = gTxIrqHandler[0];
    }
    else if(huart->Instance == USART3)
    {
        gUsart3TxCpltFlag = 1;
		TxIrqHandler = gTxIrqHandler[2];
    }
	if(TxIrqHandler != NULL)
	{
		TxIrqHandler(NULL);
	}
}
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	void (*RxIrqHandler)(void *arg);
	
	RxIrqHandler = NULL;
	
	if(huart->Instance == USART1)
	{
		HAL_UART_Receive_IT(&huart1,(unsigned char *)&RxUART1,1);
		if(gReceiveUART1 != NULL)
		{
			gReceiveUART1->Write(gReceiveUART1,(unsigned char*)&RxUART1,1);
		}
		if(RxIrqHandler != NULL)
		{
			RxIrqHandler((unsigned char *)&RxUART1);
		}
	}
	
	else if(huart->Instance == USART3)
	{
		HAL_UART_Receive_IT(&huart3,(unsigned char *)&RxUART3,1);
		RxIrqHandler = gRxIrqHandler[2];		
		if(RxIrqHandler != NULL)
		{
			RxIrqHandler((unsigned char *)&RxUART3);
		}
	}
}



