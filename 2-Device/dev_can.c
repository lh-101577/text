#include "devices.h"
#include "drivers.h"
#include "Libs.h"
#include "errmo.h"
#include <string.h>

static CANDevice *gCANheadDevice = NULL;

void CANDeviceRegister(void)
{
	CANDevicesCreate();
}

int CANDeviceInsert(CANDevice *ptdev)
{
	if(ptdev == NULL) return -EIO;
	
	if(gCANheadDevice == NULL)
	{
		gCANheadDevice = ptdev;
	}
	ptdev->next = gCANheadDevice;
	gCANheadDevice = ptdev;
	
	return ESUCCESS;
}

CANDevice *CANDeviceFind(char *name)
{
	CANDevice *pbuf = gCANheadDevice;
	
	while(pbuf != NULL)
	{
		if(strstr(pbuf->name,name))
		{
			return pbuf;
		}
		pbuf = pbuf->next;
	}
	return NULL;
}
