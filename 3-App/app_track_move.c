#include "devices.h"
#include "libs.h"
#include "errmo.h"

static char gtrack[7][5] = {"PC2","PC3","PC4","PC5","PF6","PF7","PF8",};

static MotorDevice *gLFMotor = NULL;
static MotorDevice *gLBMotor = NULL;
static MotorDevice *gRFMotor = NULL;
static MotorDevice *gRBMotor = NULL;

unsigned int lost = 0;

void TIM4IrqHandle(void *arg)
{	
	volatile unsigned int track = 0;
	for(unsigned int i = 0; i < 7;i++)
	{
		GPIODevice *ptrack = IODeviceFind(gtrack[i]);
		if(ptrack == NULL) return;
		if(ptrack->Init(ptrack) != ESUCCESS) return;
		ptrack->Read(ptrack);
		track = (track<<1) + ptrack->value;
	}
	volatile unsigned short tLeft = (track & 0x70)>>4;
	volatile unsigned short tCenter = (track & 0x1C)>>2;
	volatile unsigned short tRight = (track & 0x07);
	volatile unsigned char a = tLeft >> 2;
	volatile unsigned char b = tLeft >> 1;
	volatile unsigned char c = tLeft;
	
	tLeft = (a << 2) + (b << 1) + c;
	
	a = tCenter >> 1;
	b = tCenter >> 2;
	c = tCenter;
	
	tCenter = (a << 2) + (b << 1) + c; 
	
	a = tRight;
	b = tRight >> 1;
	c = tRight >> 2;
	
	tRight = (a << 2) + (b << 1) + c; 
	
	
	if((tLeft > tCenter) && (tLeft > tRight))
	{
		lost = 0;
		gLFMotor->SetSpeet(gLFMotor,20);
		gLFMotor->SetSpeet(gLBMotor,20);
		gLFMotor->SetSpeet(gRFMotor,20);
		gLFMotor->SetSpeet(gRBMotor,20);
		
		gLFMotor->SetDirection(gLFMotor,MOTOR_CCR);
		gLFMotor->SetDirection(gLBMotor,MOTOR_CR);
		gLFMotor->SetDirection(gRFMotor,MOTOR_CCR);
		gLFMotor->SetDirection(gRBMotor,MOTOR_CR);
	}
	else if((tLeft < tCenter) && (tCenter > tRight))
	{
		lost = 0;
		gLFMotor->SetSpeet(gLFMotor,20);
		gLFMotor->SetSpeet(gLBMotor,20);
		gLFMotor->SetSpeet(gRFMotor,20);
		gLFMotor->SetSpeet(gRBMotor,20);
		
		gLFMotor->SetDirection(gLFMotor,MOTOR_CR);
		gLFMotor->SetDirection(gLBMotor,MOTOR_CR);
		gLFMotor->SetDirection(gRFMotor,MOTOR_CR);
		gLFMotor->SetDirection(gRBMotor,MOTOR_CR);
	}
	else if((tRight > tCenter) && (tLeft < tRight))
	{
		lost = 0;
		gLFMotor->SetSpeet(gLFMotor,20);
		gLFMotor->SetSpeet(gLBMotor,20);
		gLFMotor->SetSpeet(gRFMotor,20);
		gLFMotor->SetSpeet(gRBMotor,20);
		
		gLFMotor->SetDirection(gLFMotor,MOTOR_CR);
		gLFMotor->SetDirection(gLBMotor,MOTOR_CCR);
		gLFMotor->SetDirection(gRFMotor,MOTOR_CR);
		gLFMotor->SetDirection(gRBMotor,MOTOR_CCR);
	}
	else
	{	
		lost++;
		if(lost > 5000)
		{
			lost = 0;
			gLFMotor->SetSpeet(gLFMotor,0);
			gLFMotor->SetSpeet(gLBMotor,0);
			gLFMotor->SetSpeet(gRFMotor,0);
			gLFMotor->SetSpeet(gRBMotor,0);
		}
	}
}

void app_track_move(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	SPIDeviceRegister();
	TimerDeviceRegister();
	
	for(unsigned int i = 0; i < 7;i++)
	{
		GPIODevice *ptrack = IODeviceFind(gtrack[i]);
		if(ptrack == NULL) return;
		if(ptrack->Init(ptrack) != ESUCCESS) return;
	}
	
	gLFMotor = GetMotorDevice(1);
	if(gLFMotor == NULL) return;
	if(gLFMotor->Init(gLFMotor) != ESUCCESS) return;
	if(gLFMotor->Start(gLFMotor) != ESUCCESS) return;
	
	gLBMotor = GetMotorDevice(2);
	if(gLBMotor == NULL) return;
	if(gLBMotor->Init(gLBMotor) != ESUCCESS) return;
	if(gLBMotor->Start(gLBMotor) != ESUCCESS) return;
	
	gRFMotor = GetMotorDevice(3);
	if(gRFMotor == NULL) return;
	if(gRFMotor->Init(gRFMotor) != ESUCCESS) return;
	if(gRFMotor->Start(gRFMotor) != ESUCCESS) return;
	
	gRBMotor = GetMotorDevice(4);
	if(gRBMotor == NULL) return;
	if(gRBMotor->Init(gRBMotor) != ESUCCESS) return;
	if(gRBMotor->Start(gRBMotor) != ESUCCESS) return;

	TimerDevice *pTIM4 = TimerDeviceFind("TIM4");
	if(pTIM4 == NULL) return;
	pTIM4->IrqHandler = TIM4IrqHandle;
	if(pTIM4->Init(pTIM4) != ESUCCESS) return;
	if(pTIM4->Control(pTIM4,SET_PREIOD_VALUE,100000) != ESUCCESS) return;
	if(pTIM4->State(pTIM4) != ESUCCESS) return;
	
	while(1)
	{
		
	}
}



