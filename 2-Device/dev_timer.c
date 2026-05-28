#include "devices.h"
#include "drivers.h"
#include "errmo.h"
#include "Libs.h"
#include <string.h>


TimerDevice *gTimerheadDevice = NULL;

void TimerDeviceRegister(void)
{
	TimerDevicesCreate();
	PWMDeviceCreate();
}
int TimerDeviceInsert(TimerDevice *Ptdev)
{
	if(Ptdev == NULL) return -EINVAL;
	if(gTimerheadDevice == NULL)
		gTimerheadDevice = Ptdev;
	Ptdev->next = gTimerheadDevice ;
	gTimerheadDevice = Ptdev;
	return ESUCCESS;
}
TimerDevice *TimerDeviceFind(char *name)
{
	TimerDevice *ptdev = gTimerheadDevice;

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


