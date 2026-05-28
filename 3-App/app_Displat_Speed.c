#include "devices.h"
#include "libs.h"
#include "errmo.h"

typedef struct SpeedData {
	unsigned int count;
	unsigned int Tick;
}SpeedData;

void clear_screen(unsigned short color);

static volatile SpeedData LFSpeed = {0,0}; 
static volatile SpeedData LBSpeed = {0,0}; 
static volatile SpeedData RFSpeed = {0,0}; 
static volatile SpeedData RBSpeed = {0,0}; 

void LFIrqHandler(void)
{
	TimerDevice *ptdev = TimerDeviceFind("TIM2");
	if(ptdev == NULL) return;
	
	LFSpeed.count++;
	LFSpeed.Tick = ptdev->GetCount(ptdev);
}
void LBIrqHandler(void)
{
	TimerDevice *ptdev = TimerDeviceFind("TIM2");
	if(ptdev == NULL) return;
	
	LBSpeed.count++;
	LBSpeed.Tick = ptdev->GetCount(ptdev);
}
void RFIrqHandler(void)
{
	TimerDevice *ptdev = TimerDeviceFind("TIM2");
	if(ptdev == NULL) return;
	
	RFSpeed.count++;
	RFSpeed.Tick = ptdev->GetCount(ptdev);
}
void RBIrqHandler(void)
{
	TimerDevice *ptdev = TimerDeviceFind("TIM2");
	if(ptdev == NULL) return;
	
	RBSpeed.count++;
	RBSpeed.Tick = ptdev->GetCount(ptdev);
}

void app_Display_Speed(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();
	
	GPIODevice *pPE2 = IODeviceFind("PE2");
	if(pPE2 == NULL) return;
	pPE2->IrqHandler = LFIrqHandler;
	if(pPE2->Init(pPE2) != ESUCCESS) return;
	
	GPIODevice *pPE3 = IODeviceFind("PE3");
	if(pPE3 == NULL) return;
	pPE3->IrqHandler = LBIrqHandler;
	if(pPE3->Init(pPE3) != ESUCCESS) return;
	
	GPIODevice *pPE4 = IODeviceFind("PE4");
	if(pPE4 == NULL) return;
	pPE4->IrqHandler = RFIrqHandler;
	if(pPE4->Init(pPE4) != ESUCCESS) return;
	
	GPIODevice *pPE5 = IODeviceFind("PE5");
	if(pPE5 == NULL) return;
	pPE5->IrqHandler = RBIrqHandler;
	if(pPE5->Init(pPE5) != ESUCCESS) return;
	
	DisplayDevice *pDisplay = GetST7789Device();
	if(pDisplay == NULL) return;
	if(pDisplay->Init(pDisplay) != ESUCCESS) return;
	clear_screen(0xFFFF);
	
	MotorDevice *pLFMotor = GetMotorDevice(1);
	if(pLFMotor == NULL) return;
	if(pLFMotor->Init(pLFMotor) != ESUCCESS) return;
	
	MotorDevice *pLBMotor = GetMotorDevice(2);
	if(pLBMotor == NULL) return;
	if(pLBMotor->Init(pLBMotor) != ESUCCESS) return;
	
	MotorDevice *pRFMotor = GetMotorDevice(3);
	if(pRFMotor == NULL) return;
	if(pRFMotor->Init(pRFMotor) != ESUCCESS) return;
	
	MotorDevice *pRBMotor = GetMotorDevice(4);
	if(pRBMotor == NULL) return;
	if(pRBMotor->Init(pRBMotor) != ESUCCESS) return;
	
	pLFMotor->SetSpeet(pLFMotor,100);
	pLBMotor->SetSpeet(pLBMotor,70);
	pRFMotor->SetSpeet(pRFMotor,40);
	pRBMotor->SetSpeet(pRBMotor,20);
	
	while(1)
	{
		SpeedData lfspeed1 = LFSpeed;
		SpeedData lbspeed1 = LBSpeed;
		SpeedData rfspeed1 = RFSpeed;
		SpeedData rbspeed1 = RBSpeed;
		mdelay(1000);
		SpeedData lfspeed2 = LFSpeed;
		SpeedData lbspeed2 = LBSpeed;
		SpeedData rfspeed2 = RFSpeed;
		SpeedData rbspeed2 = RBSpeed;
		
		SpeedData lfspeed;
		lfspeed.count = lfspeed2.count - lfspeed1.count;
		lfspeed.Tick = lfspeed2.Tick - lfspeed1.Tick;
		SpeedData lbspeed;
		lbspeed.count = lbspeed2.count - lbspeed1.count;
		lbspeed.Tick = lbspeed2.Tick - lbspeed1.Tick;
		SpeedData rfspeed;
		rfspeed.count = rfspeed2.count - rfspeed1.count;
		rfspeed.Tick = rfspeed2.Tick - rfspeed1.Tick;
		SpeedData rbspeed;
		rbspeed.count = rbspeed2.count - rbspeed1.count;
		rbspeed.Tick = rbspeed2.Tick - rbspeed1.Tick;
		
		float Speed1 = lfspeed.count * 25.0 / lfspeed.Tick;
		float Speed2 = lbspeed.count * 25.0 / lbspeed.Tick;
		float Speed3 = rfspeed.count * 25.0 / rfspeed.Tick;
		float Speed4 = rbspeed.count * 25.0 / rbspeed.Tick;
		{
			char str[64] = {0};
			sprintf(str,"speed1:%.2f \t speed2:%.2f",Speed1,Speed2);
			ShowStringEN(str,0,0,0x0000);
		}
		{
			char str[64] = {0};
			sprintf(str,"speed3:%.2f \t speed4:%.2f",Speed3,Speed4);
			ShowStringEN(str,0,16,0x0000);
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


