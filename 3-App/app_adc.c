#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

void clear_screen(unsigned short color);

void app_adc_txet(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();
	ADCDeviceRegister();
	
	ADCDevice *pLightADC = ADCDeviceFind("ADC1 IN10");
	if(pLightADC == NULL) return;
	int ret = pLightADC->Init(pLightADC);
	if(ret != ESUCCESS) return;
	
	ADCDevice *pDisp = ADCDeviceFind("ADC1 IN11");
	if(pDisp == NULL) return;
	ret = pDisp->Init(pDisp);
	if(ret != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0x0000);
	
	while(1)
	{
		unsigned short value = 0;
		ret = pLightADC->Read(pLightADC,&value,1);
		if(ret != 1) return;
		char str[16];
		sprintf(str,"power = %.4d",value);
		ShowStringEN(str,0,0,0xFFFF);
		
		ret = pDisp->Read(pDisp,&value,1);
		if(ret != 1) return;
		sprintf(str,"Light = %.4d",value);
		ShowStringEN(str,0,16,0xFFFF);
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

