#include "devices.h"
#include "errmo.h"
#include "Libs.h"

static int ULTRADevInit(struct ULTRADev *ptdev);
static int ULTRADevRead(struct ULTRADev *ptdev);

static GPIODevice *pTrig = NULL;
static GPIODevice *pEcho = NULL;
static TimerDevice *pTime = NULL;


ULTRADevice gUltraDevice = {
	.distance = 0,
	.Init = ULTRADevInit,
	.Read = ULTRADevRead 
};

ULTRADevice *GetUltraDevice(void)
{
	return &gUltraDevice;
}
static int ULTRADevInit(struct ULTRADev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	pTrig = IODeviceFind("PD6");
	if(pTrig == NULL) return -EIO;
	if(pTrig->Init(pTrig) != ESUCCESS) return -EINVAL; 
	
	pEcho = IODeviceFind("PD7");
	if(pEcho == NULL) return -EIO;
	if(pEcho->Init(pEcho) != ESUCCESS) return -EINVAL; 
	
	pTime = TimerDeviceFind("TIM5");
	if(pTime == NULL) return -EIO;
	if(pTime->Init(pTime) != ESUCCESS) return -EINVAL; 
	if(pTime->Control(pTime,SET_PRESCALER_VALUE,84) != ESUCCESS) return -EIO;
	
	return ESUCCESS;
	
}
static int ULTRADevRead(struct ULTRADev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	if(pTrig == NULL) return -EINVAL;
	if(pEcho == NULL) return -EINVAL;
	if(pTime == NULL) return -EINVAL;
	
	pTrig = IODeviceFind("PD6");
	if(pTrig == NULL) return -EIO;
	
	pEcho = IODeviceFind("PD7");
	if(pEcho == NULL) return -EIO;
	
	pTime = TimerDeviceFind("TIM5");
	if(pTime == NULL) return -EIO;
	
	pEcho->Read(pEcho);
	pTrig->Write(pTrig,1);
	udelay(20);
	pTrig->Write(pTrig,0);
	
	unsigned int timer = 10000;
	while(pEcho->value == 0 && timer != 0)
	{
		pEcho->Read(pEcho);
		timer--;
		udelay(1);
	}
	if(pTime->State(pTime) != ESUCCESS) return -EIO;
	
	timer = 10000;
	while(pEcho->value == 1 && timer != 0)
	{
		pEcho->Read(pEcho);
		timer--;
		udelay(1);
	}
	
	unsigned int tick = pTime->GetCount(pTime);
	if(pTime->Stop(pTime) != ESUCCESS) return -EIO;

	ptdev->distance = tick * 34.0 / 2/ 1000;
	
	return ESUCCESS;
}

