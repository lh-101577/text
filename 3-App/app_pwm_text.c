#include "devices.h"
#include "libs.h"
#include "errmo.h"


void app_pwm_test(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	TimerDeviceRegister();
	
//	MotorDevice *ptdev = GetMotorDevice(4);
//	if(ptdev == NULL) return;
//	int ret = ptdev->Init(ptdev);
//	if(ret != ESUCCESS) return;
//	
//	ptdev->SetSpeet(ptdev,0);
//	ptdev->SetDirection(ptdev,MOTOR_CR);
//	ptdev->Start(ptdev);
	
	PWMDevice * ppwm = PWMDeviceFind("TIM1 PWM1");
	if(ppwm == NULL) return;
	if(ppwm->Init(ppwm) != ESUCCESS) return;
	if(ppwm->State(ppwm) != ESUCCESS) return;
	
	unsigned int fig = 1000000000;
	
	if(ppwm->Control(ppwm,SET_PREIOD_VALUE,fig) != ESUCCESS) return;
	if(ppwm->Control(ppwm,SET_PULSE_VALUE,fig - 1)!= ESUCCESS) return;

	
	while(1)
	{
		
	}
//	unsigned int speet = 0;
//	unsigned int dir = 0;
//	while(1)
//	{
//		if(dir == 0)
//			speet++;
//		else
//			speet--;
//		if(speet == 100)
//		{
//			speet = 99;
//			dir = 1;
//		}
//		else if(speet == 0)
//		{
//			speet = 1;
//			dir = 0;
//		}
//		ptdev->SetSpeet(ptdev,speet);
//		mdelay(50);
//		ptdev->SetSpeet(ptdev,0);

//	}

}

