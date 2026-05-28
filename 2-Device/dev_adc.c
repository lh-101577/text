#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "Libs.h"
#include <string.h>


static ADCDevice *gADCheadDevice = NULL;

void ADCDeviceRegister(void)
{
	ADCDevicesCreate();
}
int ADCDeviceInsert(ADCDevice *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	if(gADCheadDevice == NULL)
		gADCheadDevice = Ptdev;
	Ptdev->next = gADCheadDevice ;
	gADCheadDevice = Ptdev;
	return ESUCCESS;
}
ADCDevice *ADCDeviceFind(char *name)
{
	ADCDevice *ptdev = gADCheadDevice;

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


