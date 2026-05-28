#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "stm32f4xx_hal.h"
#include "string.h"

UARTDEVICE *gHearduart = NULL;

void UartDeviceRegister(void)
{
	USRTDevicesCreate();
}

int UartDeviceInsert(UARTDEVICE *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	if(gHearduart == NULL)
		gHearduart = Ptdev;
	Ptdev->next = gHearduart ;
	gHearduart = Ptdev;
	return ESUCCESS;
}

UARTDEVICE *UartDeviceFind(char *name)
{
	UARTDEVICE *ptdev = gHearduart;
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



