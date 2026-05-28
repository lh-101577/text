#include "devices.h"
#include "libs.h"
#include "errmo.h"

void app_servo_test(void)
{
	GPIO_Portfun();
	UartDeviceRegister();
	TimerDeviceRegister();

	ServoDevice * pServo = GetServoDevice();
	if(pServo == NULL) return;
	if(pServo->Init(pServo) != ESUCCESS) return;
	if(pServo->ServoAngle(pServo,45) != ESUCCESS) return;
	if(pServo->Stop(pServo) != ESUCCESS) return;
	
	unsigned int angle = 0;
	unsigned int dir = 0;
	while(1)
	{
		if(dir == 0)
			angle++;
		else
			angle--;
		if(angle == 180)
			dir = 1;
		else if(angle == 0)
			dir = 0;
		pServo->ServoAngle(pServo,angle);
		mdelay(50);
	}
}
