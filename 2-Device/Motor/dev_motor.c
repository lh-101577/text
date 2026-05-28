#include "devices.h"
#include "libs.h"
#include "errmo.h"

static int MotorDevInit(struct MotorDev *ptdev);
static int MotorDevstart(struct MotorDev *ptdev);
static int MotorDevStop(struct MotorDev *ptdev);
static int MotorDevSetSpeet(struct MotorDev *ptdev,unsigned int valut);
static int MotorDevSetDirection(struct MotorDev *ptdev,unsigned char set_dir);

static unsigned char CRIOs[MOTOR_NUM][5] = {"PG6","PG8","PG11","PG13"};
static unsigned char CCRIOs[MOTOR_NUM][5] = {"PG7","PG9","PG12","PG14"};
static unsigned char PWMs[MOTOR_NUM][10] = {"TIM8 PWM1","TIM8 PWM2","TIM8 PWM3","TIM8 PWM4"};


static MotorDevice gLFMotor = {
	.channel = 1,
	.Status = MOTOR_STOP,
	.dir = MOTOR_CR,
	.Init = MotorDevInit,
	.Start = MotorDevstart,
	.Stop = MotorDevStop,
	.SetSpeet = MotorDevSetSpeet,
	.SetDirection =  MotorDevSetDirection
};
static MotorDevice gLBMotor = {
	.channel = 2,
	.Status = MOTOR_STOP,
	.dir = MOTOR_CR,
	.Init = MotorDevInit,
	.Start = MotorDevstart,
	.Stop = MotorDevStop,
	.SetSpeet = MotorDevSetSpeet,
	.SetDirection =  MotorDevSetDirection
};
static MotorDevice gRFMotor = {
	.channel = 3,
	.Status = MOTOR_STOP,
	.dir = MOTOR_CR,
	.Init = MotorDevInit,
	.Start = MotorDevstart,
	.Stop = MotorDevStop,
	.SetSpeet = MotorDevSetSpeet,
	.SetDirection =  MotorDevSetDirection
};
static MotorDevice gRBMotor = {
	.channel = 4,
	.Status = MOTOR_STOP,
	.dir = MOTOR_CR,
	.Init = MotorDevInit,
	.Start = MotorDevstart,
	.Stop = MotorDevStop,
	.SetSpeet = MotorDevSetSpeet,
	.SetDirection =  MotorDevSetDirection
};

static MotorDevice *gMotors[MOTOR_NUM] = {
	&gLFMotor,&gLBMotor,&gRFMotor,&gRBMotor
};

MotorDevice *GetMotorDevice(unsigned int channel)
{
	return gMotors[channel - 1];
}

static int MotorDevInit(struct MotorDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	unsigned char channel = ptdev->channel - 1;
	
	GPIODevice *pCRIO = IODeviceFind((char *)&CRIOs[channel][0]);
	if(pCRIO == NULL) return -EINVAL;
	if(pCRIO->Init(pCRIO) != ESUCCESS) return EIO;
	
	GPIODevice *pCCRIO = IODeviceFind((char *)&CCRIOs[channel][0]);
	if(pCCRIO == NULL) return -EINVAL;
	if(pCCRIO->Init(pCCRIO) != ESUCCESS) return EIO;
	
	PWMDevice *pPWM = PWMDeviceFind((char *)&PWMs[channel][0]);
	if(pPWM == NULL) return -EINVAL;
	if(pPWM->Init(pPWM) != ESUCCESS) return EIO;
	if(pPWM->Control(pPWM,SET_PREIOD_VALUE,1000000) != ESUCCESS) return -EIO;
	int ret = pPWM->State(pPWM);
	if(ret != ESUCCESS) return -EIO;
	
	ret = MotorDevStop(ptdev);
	if(ret != ESUCCESS) return -EIO;
	ret = MotorDevSetDirection(ptdev,MOTOR_CR);
	if(ret != ESUCCESS) return -EIO;
	
	return ESUCCESS;
}
 
static int MotorDevstart(struct MotorDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->Status == 1) return ESUCCESS;
	
	unsigned char channel = ptdev->channel - 1;
	
	GPIODevice *pCRIO = IODeviceFind((char *)&CRIOs[channel][0]);
	if(pCRIO == NULL) return -EINVAL;
	
	GPIODevice *pCCRIO = IODeviceFind((char *)&CCRIOs[channel][0]);
	if(pCCRIO == NULL) return -EINVAL;
	
	unsigned int dir = ptdev->dir;
	
	pCRIO->Write(pCRIO,dir);
	pCCRIO->Write(pCCRIO,!dir);
	ptdev->Status = MOTOR_START;
	
	return ESUCCESS;
	
	
}
static int MotorDevStop(struct MotorDev *ptdev)
{
	if(ptdev == NULL) return -EINVAL;
	
	if(ptdev->Status == 0) return ESUCCESS;
	
	unsigned char channel = ptdev->channel - 1;
	
	GPIODevice *pCRIO = IODeviceFind((char *)&CRIOs[channel][0]);
	if(pCRIO == NULL) return -EINVAL;
	
	GPIODevice *pCCRIO = IODeviceFind((char *)&CCRIOs[channel][0]);
	if(pCCRIO == NULL) return -EINVAL;
			
	pCRIO->Write(pCRIO,0);
	pCCRIO->Write(pCCRIO,0);
	ptdev->Status = MOTOR_STOP;
	
	return ESUCCESS;
}

static int MotorDevSetSpeet(struct MotorDev *ptdev,unsigned int valut)
{
	if(ptdev == NULL) return -EINVAL;
	
	unsigned char channel = ptdev->channel - 1;
	
	PWMDevice *pPWM = PWMDeviceFind((char *)&PWMs[channel][0]);
	if(pPWM == NULL) return -EINVAL;
	
	if(valut == 0) 
	{
		MotorDevStop(ptdev);
		return ESUCCESS;
	}
	
	unsigned int speet = valut * 1000000 / 100;
	int ret = pPWM->Control(pPWM,SET_PULSE_VALUE,speet);
	if(ret != ESUCCESS) return EIO;
	
    if(ptdev->Status != MOTOR_START)
    {
        int ret = MotorDevstart(ptdev);
        if(ESUCCESS != ret) return ret;
    }

	return ESUCCESS;
}
static int MotorDevSetDirection(struct MotorDev *ptdev,unsigned char set_dir)
{
	if(ptdev == NULL) return -EINVAL;
		
	unsigned char channel = ptdev->channel - 1;
	
	GPIODevice *pCRIO = IODeviceFind((char *)&CRIOs[channel][0]);
	if(pCRIO == NULL) return -EINVAL;
	
	GPIODevice *pCCRIO = IODeviceFind((char *)&CCRIOs[channel][0]);
	if(pCCRIO == NULL) return -EINVAL;
	
	pCRIO->Write(pCRIO,set_dir);
	pCCRIO->Write(pCCRIO,!set_dir);
	
	ptdev->dir = set_dir;
	
	return ESUCCESS;
}

