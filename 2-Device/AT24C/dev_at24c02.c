#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include "string.h"

static int AT24CDevInit(struct AT24CDev *ptdev);
static int AT24CDevWrite(struct AT24CDev *ptdev,unsigned short addr,unsigned char *wbuf,unsigned short length);
static int AT24CDevRead(struct AT24CDev *ptdev,unsigned short addr,unsigned char *rbuf,unsigned short length);


static AT24CDevice gat24cDev = {
	.name = "AT24C02",
	.Init = AT24CDevInit,
	.Write = AT24CDevWrite,
	.Read = AT24CDevRead
}; 

AT24CDevice *GetAT24C02Device(void)
{
	return &gat24cDev;
}

static int AT24CDevInit(struct AT24CDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	I2CDevice *pi2c = I2CDeviceFind("I2C1");
	if(pi2c == NULL) return -ENODEV;
	if(pi2c->Init(pi2c) != ESUCCESS) return -EIO;
	
	pi2c->slave_addr = 0x50;
	
	return ESUCCESS;
}

int AT24C02WriteByt(unsigned char addr,unsigned short Data)
{
	I2CDevice *pi2c = I2CDeviceFind("I2C1");
	if(pi2c == NULL) return -ENODEV;
	
	unsigned char buf[2] = {addr,Data};
	
	int ret = pi2c->Write(pi2c,buf,2);
	if(ret != 2) return -EIO;
	
	mdelay(5);
	
	return ESUCCESS;
}
int AT24C02PageWrite(unsigned char addr,unsigned char *Data,unsigned short length)
{
	I2CDevice *pi2c = I2CDeviceFind("I2C1");
	if(pi2c == NULL) return -ENODEV;
	
	unsigned char buf[9] = {addr};
	
	memcpy(&buf[1],Data,length);
	
	int ret = pi2c->Write(pi2c,buf,length+1);
	if(ret != length +1) return -EIO;
	
	mdelay(5);
	
	return ESUCCESS;
}
static int AT24CDevWrite(struct AT24CDev *ptdev,unsigned short addr,unsigned char *wbuf,unsigned short length)
{
	if(ptdev ==NULL) return -EINVAL;
	if(addr > MEM_SIZE_MAX) return -EINVAL;
	if(wbuf == NULL) return -EINVAL;
	if(length == 0) return -EINVAL;
	
	unsigned short Init_len = length;
	
	unsigned char Num = addr % PAGE_SIZE;
	
	if(Num != 0)
	{
		unsigned char size = 0;
		size = PAGE_SIZE - Num;
		AT24C02PageWrite(addr,(unsigned char *)wbuf,size);
		addr = addr + size;
		wbuf = wbuf + size;
		length = length - size;
	}
	while(length)
	{
		unsigned char *pbuf = wbuf;
		unsigned char size = 0;
		if(length > PAGE_SIZE)
		{
			size = PAGE_SIZE;
		}
		else 
		{
			size = length;
		}
		AT24C02PageWrite(addr,wbuf,size);
		addr = addr + size;
		wbuf = wbuf + size;
		length = length - size;
	}
	return Init_len;
}
static int AT24CDevRead(struct AT24CDev *ptdev,unsigned short addr,unsigned char *rbuf,unsigned short length)
{
	if(ptdev ==NULL) return -EINVAL;
	if(addr > MEM_SIZE_MAX) return -EINVAL;
	if(rbuf == NULL) return -EINVAL;
	if(length == 0) return -EINVAL;
	
	I2CDevice *pi2c = I2CDeviceFind("I2C1");
	if(pi2c == NULL) return -ENODEV;

	
	int ret = pi2c->Write(pi2c,(unsigned char *)&addr,1);
	if(ret != 1) return -EIO;
	
	ret = pi2c->Read(pi2c,(unsigned char *)rbuf,length);
	if(ret != length) return -EIO;
	
	return length;
}
