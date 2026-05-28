#include "devices.h"
#include "./drv-config/i2c_config.h"
#include "errmo.h"
#include "Libs.h"
#include "i2c.h"

static int I2CDevInit(struct I2CDev *ptdev);
static int I2CDevWrite(struct I2CDev *ptdev,unsigned char *buf,unsigned int length);
static int I2CDevRead(struct I2CDev *ptdev,unsigned char *buf,unsigned int length);

static volatile unsigned char gTxCpltFlag = 0;
static volatile unsigned char gRxCpltFlag = 0;
void I2CRxWaitCplt(void);
void I2CTxWaitCplt(void);
	
static I2CDevice gI2CDevice[] = {
	I2C1Dev
};

void I2CDevicesCreate(void)
{
	unsigned int Num = sizeof(gI2CDevice) / sizeof(struct I2CDev);
	for(unsigned i = 0; i < Num; i++)
	{
		if(I2CDeviceInsert(&gI2CDevice[i]) != ESUCCESS)
			return;
	}	
}

static int I2CDevInit(struct I2CDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	switch(ptdev->channel)
	{
		case 1 :
		{
			ptdev->own_addr = hi2c1.Init.OwnAddress1;
			break;
		}
		case 2 : case 3: break;
		default : break;
	}
	return ESUCCESS;
}
static int I2CDevWrite(struct I2CDev *ptdev,unsigned char *buf,unsigned int length)
{
	if(ptdev == NULL) return -EINVAL;
	
	unsigned int Init_length = length;
	
	switch(ptdev->channel)
	{
		case 1 :
		{
            unsigned char *pbuf = buf;
			if(length == 1)
			{
				HAL_StatusTypeDef status = HAL_I2C_Master_Transmit_IT(&hi2c1,ptdev->slave_addr << 1,buf,length);
				if(status != HAL_OK) return -EIO;
				I2CTxWaitCplt();
				break;
			}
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
				HAL_StatusTypeDef status = HAL_I2C_Master_Transmit_DMA(&hi2c1,ptdev->slave_addr << 1,pbuf,size);
				if(status != HAL_OK) return -EIO;
				I2CTxWaitCplt();
				pbuf += size;
				length -= size;
			}
			break;
		}
		case 2 : case 3: break;
		default : break;
	}
	return Init_length;
}
static int I2CDevRead(struct I2CDev *ptdev,unsigned char *buf,unsigned int length)
{
    if(NULL == ptdev)   return -EINVAL;
    if(NULL == buf)   return -EINVAL;
    if(0 == length)   return -EINVAL;
    
    unsigned int init_len = length;
    
    switch(ptdev->channel)
    {
        case 1:
        {
            unsigned char *pbuf = buf;
            if(length == 1)
            {
                HAL_StatusTypeDef status = HAL_I2C_Master_Receive_IT(&hi2c1, ptdev->slave_addr<<1, buf, length);
                if(HAL_OK != status)    return -EIO;
                I2CRxWaitCplt();
                break;
            }
            while(length)
            {
                unsigned int size = 0;
                if(length >= 65536)
                    size = 65535;
                else
                    size = length;
                HAL_StatusTypeDef status = HAL_I2C_Master_Receive_DMA(&hi2c1, ptdev->slave_addr<<1, pbuf, size);
                if(HAL_OK != status)    return -EIO;
                I2CRxWaitCplt();
                pbuf += size;
                length -= size;
            }
            break;
        }
        case 2:case 3:break;
        default:break;
    }
    return (int)init_len;
}

void I2CTxWaitCplt(void)
{
	while(gTxCpltFlag != 1);
	gTxCpltFlag = 0;
}

void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(hi2c->Instance == I2C1)
	{
		gTxCpltFlag = 1;
	}
}

void I2CRxWaitCplt(void)
{
	while(gRxCpltFlag != 1);
	gRxCpltFlag = 0;
}

void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
	if(hi2c->Instance == I2C1)
	{
		gRxCpltFlag = 1;
	}
}

