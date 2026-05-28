#include "devices.h"
#include "errmo.h"
#include "Libs.h"

static int DHT11Init(struct DHT11Dev *ptdev);
static int DHT11Read(struct DHT11Dev *ptdev);

DHT11Device gDht11Device = {
	.temp = 0,
	.humi = 0,
	.Init = DHT11Init,
	.Read = DHT11Read
};

DHT11Device *GetDHT11Device(void)
{
	return &gDht11Device;
}

static void delay_us(unsigned int us)
{
	us = us * 45;
	while(us--);
}

static int DHT11Init(struct DHT11Dev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	GPIODevice *pIO = IODeviceFind("PB5");
	if(pIO == NULL) return -EIO;
	if(pIO->Init(pIO) != ESUCCESS) return -EIO;
	
	return ESUCCESS;
}
static int DHT11Read(struct DHT11Dev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	GPIODevice *pIO = IODeviceFind("PB5");
	if(pIO == NULL) return -EIO;
	
	pIO->Write(pIO,0);
	mdelay(20);
	
	pIO->Write(pIO,1);
	
	unsigned int timeout = 100;
	while(pIO->value == 1 && timeout != 0)
	{
		pIO->Read(pIO);
		delay_us(1);
		timeout--;
	}
	if(pIO->value == 1 && timeout == 0) return -EIO;
	
	timeout = 100;
	while(pIO->value == 0 && timeout != 0)
	{
		pIO->Read(pIO);
		delay_us(1);
		timeout--;
	}
	if(pIO->value == 0 && timeout == 0) return -EIO;
	
	timeout = 100;
	while(pIO->value == 1 && timeout != 0)
	{
		pIO->Read(pIO);
		delay_us(1);
		timeout--;
	}
	if(pIO->value == 1 && timeout == 0) return -EIO;
	
	long long Data = 0;

	for(unsigned char i = 0; i < 40; i ++)
	{
		timeout = 100;
		while(pIO->value == 0 && timeout != 0)
		{
			pIO->Read(pIO);
			delay_us(1);
			timeout--;
		}
		if(pIO->value == 0 && timeout == 0) return -EIO;
		
		delay_us(30);
		pIO->Read(pIO);
		if(pIO->value == 1)
		{
			Data = (Data<<1) + 1;
			timeout = 100;
			while(pIO->value == 1 && timeout != 0)
			{
				pIO->Read(pIO);
				delay_us(1);
				timeout--;
			}
			if(pIO->value == 1 && timeout == 0) return -EIO;
		}
		else 
		{
			Data = (Data<<1) + 0;
		}
	}
	timeout = 100;
	while(pIO->value == 0 && timeout != 0)
	{
		pIO->Read(pIO);
		delay_us(1);
		timeout--;
	}
	if(pIO->value == 0 && timeout == 0) return -EIO;
	
	unsigned int crc = Data & 0xFF;
	unsigned int temp_xs = (Data>>8) & 0xFF;
	unsigned int temp_zs = (Data>>16) & 0xFF;
	unsigned int humi_xs = (Data>>24) & 0xFF;
	unsigned int humi_zs = (Data>>32) & 0xFF;
	
	if(crc == (temp_xs + temp_zs + humi_xs + humi_zs))
	{
		ptdev->humi = humi_zs;
		ptdev->temp = temp_zs;
		return ESUCCESS;
	}
	
	return -EIO;
}
	
	

