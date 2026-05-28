#ifndef __DEV_TIMER_H
#define __DEV_TIMER_H

typedef enum {
	SET_PRESCALER_VALUE	 = 	1<<1,
	SET_PREIOD_VALUE	 = 	1<<2,
	SET_CLKDIV_VALUE	 = 	1<<3,	
	GET_PREIOD_VALUE	 =  1<<4,
	SET_PULSE_VALUE		 =	1<<5,
	GET_PULSE_VALUE		 =	1<<6,
}TimerCtrlItem;

typedef struct TimerDev{
	char *name;
	void *prot;
	unsigned char channel;
	unsigned char status;
	int (*Init)(struct TimerDev *ptdev);
	int (*State)(struct TimerDev *ptdev);
	int (*Stop)(struct TimerDev *ptdev);
	int (*GetCount)(struct TimerDev *ptdev);
	int (*Control)(struct TimerDev *ptdev,unsigned int cmd,unsigned int fig);
	void (*IrqHandler)(void *arg);
	struct TimerDev *next;
}TimerDevice;

void TimerDeviceRegister(void);
int TimerDeviceInsert(TimerDevice *Ptdev);
TimerDevice *TimerDeviceFind(char *name);

#endif /* __DEV_TIMER_H */
