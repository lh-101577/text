#include "devices.h"
#include "drivers.h"
#include "Libs.h"

#include "stm32f4xx_hal.h"

void uart_text(void)
{
	UartDeviceRegister();
	GPIO_Portfun();
	
	GPIODevice *KeyPtdev = IODeviceSeek("Key1");
	if(KeyPtdev == NULL) return;
	
	UARTDEVICE *uartPtdev = UartDeviceFind("Debug UART");
	if(uartPtdev == NULL) return;
	
	GPIODevice *ledPtdev = IODeviceSeek("LED1");
	if(ledPtdev == NULL) return;
	
	
	
	uartPtdev->Init(uartPtdev);
	ledPtdev->Init(ledPtdev);
	KeyPtdev->Init(KeyPtdev);
	
	printf("hello World!\r\n");
//	uartPtdev->Write(uartPtdev,(unsigned char*)"hello World!\r\n",15);
	
	while(1)
	{
		char c = 0;
		uartPtdev->Read(uartPtdev,(unsigned char*)&c,1);
		if(c == 'a')
		{
			ledPtdev->Write(ledPtdev,0);
		}
		if(c == 'b')
		{
			ledPtdev->Write(ledPtdev,1);
		}
		if(KeyPtdev->Read(KeyPtdev) == 0)
		{			
			HAL_Delay(50);
			if(KeyPtdev->Read(KeyPtdev) == 0)
			{
				uartPtdev->Write(uartPtdev,(unsigned char*)"hello World!\r\n",16);
			}
		}
	}
}
