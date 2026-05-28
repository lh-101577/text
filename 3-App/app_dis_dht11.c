#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_Dht11_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();

	DHT11Device *pDht11 = GetDHT11Device();
	if(pDht11 == NULL) return;
	if(pDht11->Init(pDht11) != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0xFFFF);
	
	while(1)
	{
		if(ESUCCESS == pDht11->Read(pDht11))
        {
            clear_screen(0xFFFF);
			char str[16];
			sprintf(str,"T %d	\t	H %d",pDht11->temp,pDht11->humi);
            ShowStringEN(str, 0, 0, 0x0000);
        }
		mdelay(1500);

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

