#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "stm32f4xx_hal.h"
#include "string.h"

SPIDevice *gSPIheadDevice = NULL;

void SPIDeviceRegister(void)
{
	SPIDevicesCreate();
}
int SPIDeviceInsert(SPIDevice *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	if(gSPIheadDevice == NULL)
		gSPIheadDevice = Ptdev;
	Ptdev->next = gSPIheadDevice ;
	gSPIheadDevice = Ptdev;
	return ESUCCESS;

}
SPIDevice *SPIDeviceFind(char *name)
{
	SPIDevice *ptdev = gSPIheadDevice;
	while(ptdev != NULL)
	{
		if(strstr(ptdev->name,name))
		{
			return ptdev;
		}
		ptdev = ptdev->next ;
	}
	return NULL;

}


