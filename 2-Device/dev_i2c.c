#include "devices.h"
#include "drivers.h"
#include "Libs.h"
#include "errmo.h"
#include "string.h"

static I2CDevice *gI2CheadDevice = NULL;

void I2CDeviceRegister(void)
{
	I2CDevicesCreate();
}

int I2CDeviceInsert(I2CDevice *Ptdev)
{
	if(Ptdev == NULL) return -EIO;
	
	if(gI2CheadDevice == NULL)
		gI2CheadDevice = Ptdev;
	Ptdev->next = gI2CheadDevice;
	gI2CheadDevice = Ptdev;
	return ESUCCESS;
}

I2CDevice *I2CDeviceFind(char *name)
{
	I2CDevice *ptdev = gI2CheadDevice;
	while(ptdev != NULL)
	{
		if(strstr(ptdev->name,name))
		{
			return ptdev;
		}
		ptdev = ptdev->next;
	}
	return NULL;	
}



