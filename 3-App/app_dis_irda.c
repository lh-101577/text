#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_irda_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();

	IrdaDevice *pirda = GetIrdaDevice();
	if(pirda == NULL) return;
	if(pirda->Init(pirda) != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0xFFFF);
	
	while(1)
	{
		if(ESUCCESS == pirda->IrdaRead(pirda))
        {
            clear_screen(0xFFFF);
            ShowStringEN(pirda->name, 88, 0, 0x0000);
            ShowStringEN(pirda->key, 120 - strlen(pirda->key)*8/2, 16, 0x0000);        
        }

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

