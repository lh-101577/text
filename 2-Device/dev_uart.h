#ifndef __DEV_UART_H
#define __DEV_UART_H

typedef struct UartDev{
	char *name;
	unsigned char channel;
	int (*Init)(struct UartDev *Ptdev);
	int(*Write)(struct UartDev *Ptdev,unsigned char* const buf,unsigned int lenght );
	int(*Read)(struct UartDev *Ptdev,unsigned char* buf,unsigned int lenght );
	void (*TxIrqHandler)(void *arg);
	void (*RxIrqHandler)(void *arg);
	struct UartDev *next;
}UARTDEVICE;

void UartDeviceRegister(void);
int UartDeviceInsert(UARTDEVICE *Ptdev);
UARTDEVICE *UartDeviceFind(char *name);

#endif /* __DEV_UART_H */
