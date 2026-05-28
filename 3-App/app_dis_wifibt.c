#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_WiFiBT_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0x0000);

	WIFIBTDevice *pWiFiBT = GetWIFIDevice();
	if(pWiFiBT == NULL) return;
	if(pWiFiBT->Init(pWiFiBT) != ESUCCESS) return;
	if(pWiFiBT->Open(pWiFiBT,"CMCC-7UKU","h17633959683") != ESUCCESS) return;
	if(pWiFiBT->Connect(pWiFiBT,4,"192.168.10.35",7979) != ESUCCESS) return;
	if(pWiFiBT->Write(pWiFiBT,7979,(unsigned char *)"hello world",12) != ESUCCESS) return;
	
	while(1)
	{
		char str[128] = {0};
		if(pWiFiBT->Read(pWiFiBT,7979,(unsigned char *)str,128) > 0)
		{
			clear_screen(0x0000);
			ShowStringEN(str,0,0,0xFFFF);
		}
		mdelay(50);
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

