#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>
static void clear_screen(unsigned short color);

void app_dac_led(void)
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
    
    IrdaDevice *pIrda = GetIrdaDevice();
    if(NULL == pIrda)   return;
    ret = pIrda->Init(pIrda);
    if(ESUCCESS != ret) return;
    
    DACDevice *pDAC = DACDeviceFind("DAC1 CH1");
    if(NULL == pDAC)   return;
    ret = pDAC->Init(pDAC);
    if(ESUCCESS != ret) return;
    
    unsigned short dac_value = 3000;
    unsigned char status = 0;   // 0-3000, 1-4000
    while(1)
    {
        pIrda->IrdaRead(pIrda);
        if(strstr(pIrda->key, "Open"))  // 切换DAC输出值3000-4000
        {
            status = !status;
            if(status == 0)
                dac_value = 3000;
            else
                dac_value = 4000;
        }
        else if(strstr(pIrda->key, "+"))  // DAC输出值增加
        {
            dac_value = dac_value + 100;
            if(dac_value>=4000) dac_value = 4000;
        }
        else if(strstr(pIrda->key, "-"))  // DAC输出值减少
        {
            dac_value = dac_value - 100;
            if(dac_value<=3000) dac_value = 3000;
        }
        pDAC->Write(pDAC, &dac_value, 1);
        char str[16];
        sprintf(str, "DAC Output:%.4d", dac_value);
        ShowStringEN(str, 0, 0, 0xFFFF);
    }
}

static void clear_screen(unsigned short color)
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
