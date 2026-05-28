#include "devices.h"
#include "errmo.h"
#include "Libs.h"

static int ServoInit(struct ServoDev *ptdev);
static int ServoStart(struct ServoDev *ptdev);
static int ServoStop(struct ServoDev *ptdev);
static int ServoServoAngle(struct ServoDev *ptdev,int angle);


static ServoDevice gservodevice = {
	.name = "servo",
	.status = 0,
	.angle = 0,
	.Init = ServoInit,
	.Start = ServoStart,
	.Stop = ServoStop,
	.ServoAngle = ServoServoAngle
};

ServoDevice *GetServoDevice(void)
{
	return &gservodevice;
}

static int ServoInit(struct ServoDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	PWMDevice *ppwm = PWMDeviceFind("TIM3 PWM3");
	if(ppwm == NULL) return -EIO;
	if(ppwm->Init(ppwm) != ESUCCESS) return -EIO;
	if(ppwm->Control(ppwm,SET_PREIOD_VALUE,20000000) != ESUCCESS) return -EIO;
	if(ppwm->Control(ppwm,SET_PULSE_VALUE,500000) != ESUCCESS) return -EIO;	
	if(ppwm->State(ppwm) != ESUCCESS) return -EIO;
	
	ptdev->status = SERVO_STOP;
	ptdev->angle = 0;
	
	return ESUCCESS;
	
}
static int ServoStart(struct ServoDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->status == SERVO_START) return ESUCCESS;
	
	PWMDevice *ppwm = PWMDeviceFind("TIM3 PWM3");
	if(ppwm == NULL) return -EIO;
	
	if(ppwm->State(ppwm) != ESUCCESS) return -EIO;
	ptdev->status = SERVO_START;
	return ESUCCESS;
	
}
static int ServoStop(struct ServoDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->status == SERVO_STOP) return ESUCCESS;
	
	PWMDevice *ppwm = PWMDeviceFind("TIM3 PWM3");
	if(ppwm == NULL) return -EIO;
	
	if(ppwm->Stop(ppwm) != ESUCCESS) return -EIO;
	ptdev->status = SERVO_STOP;
	return ESUCCESS;
}
static int ServoServoAngle(struct ServoDev *ptdev,int angle)
{
	if(ptdev == NULL) return -EINVAL;
	PWMDevice *ppwm = PWMDeviceFind("TIM3 PWM3");
	if(ppwm == NULL) return -EIO;
	
	if(ptdev->status == SERVO_STOP)
	{
		ptdev->Start(ptdev);
		ptdev->status = SERVO_START;
	}
	unsigned int pulse = angle * 500000 / 45 + 500000;
	
	int ret = ppwm->Control(ppwm,SET_PULSE_VALUE,pulse);
	if(ret != ESUCCESS) return -EIO;
}



