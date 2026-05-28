#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_distance_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();

	ULTRADevice *pdistance = GetUltraDevice();
	if(pdistance == NULL) return;
	if(pdistance->Init(pdistance) != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0xFFFF);
	
	while(1)
	{
		if(ESUCCESS == pdistance->Read(pdistance))
        {
            clear_screen(0xFFFF);
			char str[16];
			sprintf(str,"distance = %.2f",pdistance->distance);
            ShowStringEN(str, 0, 0, 0x0000);
        }
		mdelay(500);

	}
	
}

void clear_screen(unsigned short color)
{
    DisplayDevice *ptdev = GetST7789Device();
    if(NULL == ptdev)   return;
    unsigned short nbuf[240] = {0};
    for(unsigned short i = 0; i<240; i++)
    {
        nbuf[i] = color;
    }

    ptdev->FBBase = (unsigned short *)nbuf;
    for(unsigned short i = 0; i<320; i++)
    {
        ptdev->SetDisplayWindow(ptdev, 0, i, 240, i+1);
        ptdev->Flush(ptdev);
    }
}

