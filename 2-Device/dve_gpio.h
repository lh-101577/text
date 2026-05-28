#ifndef __DVE_GPIO_H
#define __DVE_GPIO_H

typedef struct Device{
	char *name;
	void *PORT;
	unsigned int Pin;
	unsigned char value;
	int (*Init)(struct Device *Pdev);
	int (*Write)(struct Device *Pdev,unsigned char stauts);
	int (*Read)(struct Device *Pdev);
	void (*IrqHandler)(void);
	struct Device *next;
}GPIODevice;

void GPIO_Portfun(void);
int IODeviceInt(GPIODevice *Pdev);
GPIODevice *IODeviceFind(char *name);

#endif 
