#include "drivers.h"
#include "devices.h"
#include "errmo.h"
#include "stm32f4xx_hal.h"
#include <string.h>

GPIODevice *ghardgpio = NULL;

void GPIO_Portfun(void)
{
	GPIO_Device();
}

int IODeviceInt(GPIODevice *Pdev)
{
	if(Pdev == NULL) return -EINVAL;
	if(ghardgpio == NULL)
	{
		ghardgpio = Pdev;
	}
	Pdev->next = ghardgpio;
	ghardgpio = Pdev;
	return ESUCCESS;
}

GPIODevice *IODeviceFind(char *name)
{
	GPIODevice *Ptdev = ghardgpio;
	
	while(Ptdev != NULL)
	{
		if(strstr(Ptdev->name,name))
		{
			return Ptdev;
		}
		Ptdev = Ptdev->next;
	}
	return NULL;
}
