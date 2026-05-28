#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_Time_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();

	RTCDevice *pRTC = GetRTCDevcie();
	if(pRTC == NULL) return;
	if(pRTC->Init(pRTC) != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0x0000);
	
	while(1)
	{
		if(pRTC->GetTime(pRTC) == ESUCCESS)
		{
			clear_screen(0x0000);
			char Date[16];
			sprintf(Date,"%.4d-%.2d-%.2d",pRTC->Date.year + 2000,pRTC->Date.month,pRTC->Date.Day);
			char Time[16];
			sprintf(Time,"%.2d-%.2d-%.2d",pRTC->Time.hour,pRTC->Time.minute,pRTC->Time.second);
			ShowStringEN(Date,80,160,0xFFFF);
			ShowStringEN(Time,88,176,0xFFFF);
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

