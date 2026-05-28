#include "devices.h"
#include <stdio.h>

struct __FILE{
    int handle;
};

FILE __stdout;

int fputc(int ch, FILE *f)
{
    (void)f;
	UARTDEVICE *Ptdev = UartDeviceFind("Debug UART");
	if(Ptdev->Write(Ptdev,(unsigned char*)&ch,1) == 1)
		return ch;    
    return 0;
}

