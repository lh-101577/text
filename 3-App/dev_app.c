#include "devices.h"
#include "stm32f4xx_hal.h"
#include "errmo.h"

void LED_text(void)
{
	GPIO_Portfun();
	
	GPIODevice *Key1 = IODeviceSeek("Key1");
	if(Key1 == NULL) return;
	
	GPIODevice *LED1 = IODeviceSeek("LED1");
	if(LED1 == NULL) return;
	

	
	if(Key1->Init(Key1) != ESUCCESS) return;
	if(LED1->Init(LED1) != ESUCCESS) return;
		
	while(1)
	{
		int state = Key1->Read(Key1);
		if(state == ESUCCESS)
			LED1->Write(LED1,Key1->value);
		HAL_Delay(100);
	}
}
