#include "devices.h"
#include "./drv-config/spi_config.h"
#include "./ring_buffer/ring_buffer.h"
#include "stm32f4xx_hal.h"
#include "spi.h"
#include "errmo.h"

static int SPI_Init(struct SPIDev *Ptdev);
static int SPI_Write(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned int length);
static int SPI_Read(struct SPIDev *Ptdev,unsigned char*rbuf,unsigned int length);
static int SPI_WriteRead(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned char*rbuf,unsigned int length);
static void TxWaitFunt(void);
static void RxWaitFunt(void);
static void TxRxWaitFunt(void);

static SPIDevice gSPIdevice[] = {SPI1Dev};

static volatile  unsigned char gTxFlat = 0;
static volatile unsigned char gRxFlat = 0;
static volatile unsigned char gTxRxFlat = 0;

void SPIDevicesCreate(void)
{
	unsigned int num = sizeof(gSPIdevice) / sizeof(struct SPIDev);
	for(unsigned int i = 0; i < num;i++)
		SPIDeviceInsert(&gSPIdevice[i]);
}
static int SPI_Init(struct SPIDev *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	switch(Ptdev->channel)
	{
		case 1:break;
		case 2:break;
		case 3:break;
		default:break;
	}
	return ESUCCESS;
}
static int SPI_Write(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned int length)
{
	if(Ptdev == NULL) return -EINVAL;
	if(tbuf == NULL) return -EINVAL;
	if(length == 0) return -EINVAL;
	
	unsigned int init_len = length;
	
	switch(Ptdev->channel)
	{
		case 1:
		{
			unsigned char *pbuf = tbuf;
			if(length == 1)
			{
				HAL_StatusTypeDef status = HAL_SPI_Transmit_IT(&hspi1,tbuf,length);
				if(status != HAL_OK) return -EIO;
				TxWaitFunt();
				break;
			}
			else
			{
				while(length != 0)
				{
					unsigned int size = 0;
					if(length >= 65536)
					{
						size = 65535;
					}
					else
					{
						size = length;
					}
					HAL_StatusTypeDef status = HAL_SPI_Transmit_DMA(&hspi1,pbuf,size);
					if(status != HAL_OK) return -EIO;
					TxWaitFunt();
					pbuf = pbuf + size;
					length = length - size;
				}
			}
		}
		case 2:break;
		case 3:break;
		default:break;
	}
	return init_len;
}
static int SPI_Read(struct SPIDev *Ptdev,unsigned char*rbuf,unsigned int length)
{
	if(Ptdev == NULL) return -EINVAL;
	if(rbuf == NULL) return -EINVAL;
	if(length == 0) return -EINVAL;
	
	unsigned int init_len = length;
	
	switch(Ptdev->channel)
	{
		case 1:
		{
			unsigned char *pbuf = rbuf;
			if(length == 1)
			{
				HAL_StatusTypeDef status = HAL_SPI_Receive_IT(&hspi1,rbuf,length);
				if(status != HAL_OK) return -EIO;
				RxWaitFunt();
				break;
			}
			else
			{
				while(length != 0)
				{
					unsigned int size = 0;
					if(length >= 65536)
					{
						size = 65535;
					}
					else
					{
						size = length;
					}
					HAL_StatusTypeDef status = HAL_SPI_Receive_DMA(&hspi1,pbuf,size);
					if(status != HAL_OK) return -EIO;
					RxWaitFunt();
					pbuf = pbuf + size;
					length = length - size;					
				}
			}
		}
		case 2:break;
		case 3:break;
		default:break;
	}
	return init_len;
}
static int SPI_WriteRead(struct SPIDev *Ptdev,unsigned char*tbuf,unsigned char*rbuf,unsigned int length)
{
	if(Ptdev == NULL) return -EINVAL;
	if(tbuf == NULL) return -EINVAL;
	if(rbuf == NULL) return -EINVAL;
	if(length == 0) return -EINVAL;
	
	unsigned int init_len = length;
	
	switch(Ptdev->channel)
	{
		case 1:
		{
			unsigned char *ptbuf = tbuf;
			unsigned char *prbuf = rbuf;
			if(length == 1)
			{
				HAL_StatusTypeDef status = HAL_SPI_TransmitReceive_IT(&hspi1,tbuf,rbuf,length);
				if(status != HAL_OK) return -EIO;
				TxRxWaitFunt();
				break;
			}
			else
			{
				while(length != 0)
				{
					unsigned int size = 0;
					if(length >= 65536)
					{
						size = 65535;
					}
					else
					{
						size = length;
					}
					HAL_StatusTypeDef status = HAL_SPI_TransmitReceive_DMA(&hspi1,ptbuf,prbuf,size);
					if(status != HAL_OK) return -EIO;
					TxRxWaitFunt();
					ptbuf = ptbuf + size;
					prbuf = prbuf + size;
					length = length - size;
				}
			}
		}
		case 2:break;
		case 3:break;
		default:break;
	}
	return init_len;
}

static void TxWaitFunt(void)
{
	while(gTxFlat == 0);
	gTxFlat = 0;
}
static void RxWaitFunt(void)
{
	while(gRxFlat == 0);
	gRxFlat = 0;
}
static void TxRxWaitFunt(void)
{
	while(gTxRxFlat == 0);
	gTxRxFlat = 0;
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		gTxFlat = 1;
	}
}
void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		gRxFlat = 1;
	}
}
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
	if(hspi->Instance == SPI1)
	{
		gTxRxFlat = 1;
	}
}

