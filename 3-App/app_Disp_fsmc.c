#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>
static void clear_screen(unsigned short color);

void app_Disp_fsmc(void)
{
	GPIO_Portfun();
    UartDeviceRegister();
    SPIDeviceRegister();
    TimerDeviceRegister();
    ADCDeviceRegister();
    DACDeviceRegister();
    
    DisplayDevice *pDisp = GetST7789Device();
    if(NULL == pDisp)   return;
    int ret = pDisp->Init(pDisp);
    if(ESUCCESS != ret) return;
    clear_screen(0x0000);
    
	unsigned short color = 0x0000;
	
    while(1)
    {
		clear_screen(color);
		color = color + 177;
    }
}

static void clear_screen(unsigned short color)
{
    DisplayDevice *ptdev = GetST7789Device();
    if(NULL == ptdev)   return;
	unsigned short *pubf = (unsigned short *)(0x68000000);
   
    for(unsigned int i = 0; i<240*320; i++)
    {
        pubf[i] = color;
    }

    ptdev->FBBase = (unsigned short *)pubf;
	ptdev->SetDisplayWindow(ptdev, 0, 0, 240, 320);
	ptdev->Flush(ptdev);
}
