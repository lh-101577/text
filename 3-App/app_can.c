#include "devices.h"
#include "libs.h"
#include "errmo.h"
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"

static void clear_screen(unsigned short color);

static void task1(void *arg)
{
	GPIODevice *pLED1 = IODeviceFind("LED1");
	if(pLED1 == NULL) vTaskDelete(NULL);
	int ret = pLED1->Init(pLED1);
	if(ret != ESUCCESS) vTaskDelete(NULL);
	while(1)
	{
		ret = pLED1->Write(pLED1,0);
		vTaskDelay(500);
		ret = pLED1->Write(pLED1,1);
		vTaskDelay(500);
	}
}
static void task2(void *arg)
{
	GPIODevice *pLED2 = IODeviceFind("LED4");
	if(pLED2 == NULL) vTaskDelete(NULL);
	int ret = pLED2->Init(pLED2);
	if(ret != ESUCCESS) vTaskDelete(NULL);
	while(1)
	{
		ret = pLED2->Write(pLED2,0);
//		if(ret != ESUCCESS) vTaskDelete(NULL);
		vTaskDelay(500);
		ret = pLED2->Write(pLED2,1);
//		if(ret != ESUCCESS) vTaskDelete(NULL);
		vTaskDelay(500);
	}
}

void app_Disp_can(void)
{
	GPIO_Portfun();
    UartDeviceRegister();
    SPIDeviceRegister();
    TimerDeviceRegister();
    ADCDeviceRegister();
    DACDeviceRegister();
	CANDeviceRegister();
    
	xTaskCreate(task1,"task1",128,NULL,2,NULL);
	xTaskCreate(task2,"task2",128,NULL,2,NULL);
	vTaskStartScheduler();
		
    DisplayDevice *pDisp = GetST7789Device();
    if(NULL == pDisp)   return;
    int ret = pDisp->Init(pDisp);
    if(ESUCCESS != ret) return;
    clear_screen(0x0000);
    
	CANDevice *pCan = CANDeviceFind("CAN1");
	if(pCan == NULL) return;
	ret = pCan->Init(pCan);
	if(ret != ESUCCESS) return;
	ret = pCan->SetFilter(pCan,0,0,1);
	if(ret != ESUCCESS)	return;
	ret = pCan->Start(pCan);
	if(ret != ESUCCESS) return;
		
    while(1)
    {
		CANFrame Frame;
		
		if(pCan->Read(pCan,&Frame) == ESUCCESS)
		{
			clear_screen(0x0000);
			char id[16];
			sprintf(id,"CAN ID:0x%X",Frame.id);
			ShowStringEN(id,0,0,0xFFFF);
			char len[16];
			sprintf(len,"CAN length:%d",Frame.length);
			ShowStringEN(len,0,16,0xFFFF);
			unsigned int col = 0;
			for(unsigned int i = 0; i < Frame.length ; i++)
			{
				char data[4];
				sprintf(data,"%.2X",Frame.data[i]);
				ShowStringEN(data,col,32,0xFFFF);
				col += 20;
			}
		}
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
