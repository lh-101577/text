#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "Libs.h"
#include <string.h>


static DACDevice *gDACheadDevice = NULL;

void DACDeviceRegister(void)
{
	DACDevicesCreate();
}
int DACDeviceInsert(DACDevice *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	if(gDACheadDevice == NULL)
		gDACheadDevice = Ptdev;
	Ptdev->next = gDACheadDevice ;
	gDACheadDevice = Ptdev;
	return ESUCCESS;
}
DACDevice *DACDeviceFind(char *name)
{
	DACDevice *ptdev = gDACheadDevice;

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


